# cpp_game_engine_ext

---

## Содержание

- [Структура репозитория](#структура-репозитория)
- [Внешние зависимости (git submodule)](#внешние-зависимости-git-submodule)
- [Слои архитектуры](#слои-архитектуры)
- [Кто с кем взаимодействует](#кто-с-кем-взаимодействует)
- [Главный цикл кадра](#главный-цикл-кадра)
- [Система событий](#система-событий)
- [Система ввода](#система-ввода)
- [Конфигурация сборки (CMake)](#конфигурация-сборки-cmake)
- [Пространства имён](#пространства-имён)
- [Сборка и запуск](#сборка-и-запуск)

---

## Структура репозитория

```
cpp_game_engine_ext/
├── CMakeLists.txt          # корень: engine + sandbox
├── README.md               # этот файл
├── engine/                 # статическая библиотека `engine`
│   ├── CMakeLists.txt      # бэкенды, defines, vendor
│   ├── includes/engine/    # публичный API (подключается через target_link)
│   │   ├── Application.h
│   │   ├── ApplicationHost.h
│   │   ├── ApplicationHostFactory.h
│   │   ├── Window.h
│   │   ├── WindowFactory.h
│   │   ├── event/          # типы событий + Event = variant
│   │   └── input/          # клавиатура, мышь, action map
│   └── src/
│       ├── engine/         # платформо-независимая логика
│       └── platform/       # реализации под ОС / GLFW / SDL / Web
│           ├── desktop/
│           ├── web/
│           ├── glfw/
│           └── sdl3/
├── sandbox/                # пример исполняемого файла
│   ├── CMakeLists.txt
│   └── main.cpp
├── .vendor/                # GLFW, SDL3 (git submodule)
├── .tools/emsdk            # Emscripten SDK (git submodule, только для Web-сборки)
└── build/                  # out-of-source сборки (CLion и т.д.)
```

**Зависимости приложения:**

| Цель       | Зависит от                         |
|-----------|-------------------------------------|
| `sandbox` | `engine` (PRIVATE)                  |
| `engine`  | GLFW **или** SDL3 (compile-time)   |

Игра/тест **не** линкуется с GLFW/SDL напрямую — только через `engine`.

---

## Внешние зависимости (git submodule)

Сторонние библиотеки лежат в репозитории как **git submodule** (см. [`.gitmodules`](.gitmodules)). Системный пакетный менеджер для них не используем.

После клона или pull с новыми submodule:

```bash
git submodule update --init --recursive
```

Клон сразу со всеми зависимостями:

```bash
git clone --recurse-submodules <url-репозитория>
```

### Список зависимостей

| Имя | Путь | Репозиторий | Зачем | Как участвует в сборке |
|-----|------|-------------|-------|-------------------------|
| **GLFW** | [`.vendor/glfw`](.vendor/glfw) | [glfw/glfw](https://github.com/glfw/glfw) | Окно и ввод с ОС (вариант window backend) | При `ENGINE_WINDOW_BACKEND=GLFW`: `add_subdirectory` в [`engine/CMakeLists.txt`](engine/CMakeLists.txt), линковка `glfw` → `engine` |
| **SDL 3** | [`.vendor/sdl3`](.vendor/sdl3) | [libsdl-org/SDL](https://github.com/libsdl-org/SDL) | То же через SDL3 (альтернативный window backend) | При `ENGINE_WINDOW_BACKEND=SDL3`: `add_subdirectory`, линковка `SDL3::SDL3` → `engine` |
| **Emscripten SDK** | [`.tools/emsdk`](.tools/emsdk) | [emscripten-core/emsdk](https://github.com/emscripten-core/emsdk.git) | Компилятор/toolchain для **Web** (`ENGINE_APPLICATION=WEB`) | **Не** линкуется в `engine`. Активация вручную перед cmake: `source .tools/emsdk/emsdk_env.sh` (после `emsdk install` / `activate` внутри каталога emsdk) |

За один проход CMake в `engine` попадает **только один** window backend — GLFW **или** SDL3 (переключатель `ENGINE_WINDOW_BACKEND`).

Игра (`sandbox` и будущие цели) зависит только от `engine`; GLFW/SDL в CMake игры указывать не нужно.

### Зафиксированные ревизии

Конкретный commit каждого submodule — источник правды:

```bash
git submodule status
```

Пример вывода (у тебя будут свои хеши после обновлений):

```text
 d7b4130… .tools/emsdk (6.0.13-1-gd7b4130)
 92dcf4c… .vendor/glfw (3.5.1-1-g92dcf4ce)
 7a47eb1… .vendor/sdl3 (release-3.4.0-…)
```

Версию upstream можно дополнительно сверить в дереве submodule: у GLFW — `project(GLFW VERSION …)` в CMake; у SDL — [`SDL_version.h`](.vendor/sdl3/include/SDL3/SDL_version.h).

### Лицензии (кратко)

| Зависимость | Лицензия |
|-------------|----------|
| GLFW | zlib/libpng-style ([LICENSE](.vendor/glfw/LICENSE.md)) |
| SDL 3 | zlib ([LICENSE](.vendor/sdl3/LICENSE.txt)) |
| emsdk / Emscripten | см. документацию и LICENSE в `.tools/emsdk` |

### Как добавить новую зависимость в список

1. `git submodule add <url> .vendor/<имя>` (toolchain — в `.tools/`, если не линкуется в рантайм).
2. Подключить в CMake (`add_subdirectory`, `FetchContent` не используем, если политика — только submodule).
3. Добавить строку в таблицу **Список зависимостей** выше и при необходимости новый `ENGINE_*` cache.

---

## Слои архитектуры

Сверху вниз (от кода игры к ОС):

```mermaid
flowchart TB
  subgraph game["Игра / sandbox"]
    AppUser["Наследник Application<br/>onInit / onUpdate / onRender"]
  end

  subgraph core["Ядро engine (platform-agnostic)"]
    App["Application"]
    Inp["input::InputSystem"]
    Ev["event::Event + dispatch"]
  end

  subgraph host["Application host (платформа цикла)"]
    DHost["DesktopApplicationHost"]
    WHost["WebApplicationHost"]
  end

  subgraph window["Window backend"]
    WAbs["engine::Window"]
    GLFW["platform::GlfwWindow"]
    SDL["platform::Sdl3Window"]
  end

  subgraph os["ОС / runtime"]
    X11["X11 / Win32 / …"]
    EMS["Emscripten main loop"]
  end

  AppUser --> App
  App --> Inp
  App --> Ev
  App --> WAbs
  DHost --> App
  WHost --> App
  WAbs --> GLFW
  WAbs --> SDL
  GLFW --> X11
  SDL --> X11
  WHost --> EMS
```

### Роли классов

| Компонент | Ответственность |
|-----------|-----------------|
| **`Application`** | Жизненный цикл игры: фазы кадра, виртуальные хуки, маршрутизация событий в `InputSystem`, флаг `shouldClose`. |
| **`ApplicationHost`** | **Владеет главным циклом** (`while` на desktop, `emscripten_set_main_loop` в web). Не знает про GLFW/SDL. |
| **`Window`** | Абстракция окна: `init` / `input` / `destroy`, колбэк событий. |
| **`*Window` (platform)** | Перевод GLFW/SDL → `event::Event`, poll событий. |
| **`WindowFactory` / `ApplicationHostFactory`** | Выбор реализации **на этапе компиляции** через CMake `ENGINE_*` и `#ifdef`. |

**Важно:** `Application` не запускает цикл сам — это делает `ApplicationHost`. Так проще развести desktop и web без `#ifdef` в игровом коде.

---

## Кто с кем взаимодействует

### Запуск (типичный `main`)

```cpp
engine::WindowDesc desc{ .title = "Game", .size = { 1280, 720 } };

MyGame app(engine::WindowFactory::create(desc));

auto host = engine::ApplicationHostFactory::create(app);
host->run();
```

1. `WindowFactory::create` → `GlfwWindow` или `Sdl3Window` (см. `ENGINE_WINDOW_BACKEND`).
2. `ApplicationHostFactory::create` → `DesktopApplicationHost` или `WebApplicationHost` (см. `ENGINE_APPLICATION`).
3. `host->run()` → `init` → цикл кадров → `destroy`.

### Внутри `Application::init`

```cpp
_window->setEventCallback([this](const event::Event& e) { onEvent(e); });
_window->init();
onInit();  // пользовательская настройка (input contexts и т.д.)
```

Окно создаётся **после** установки колбэка, чтобы GLFW/SDL не вызвали пустой `std::function`.

### Поток событий (окно → игра)

```mermaid
sequenceDiagram
  participant OS as GLFW / SDL
  participant Win as Window impl
  participant App as Application
  participant IS as InputSystem

  OS->>Win: callback / poll
  Win->>App: EventCallback(event)
  App->>App: std::visit → onEvent(конкретный тип)
  alt WindowClosed
    App->>App: _shouldClose = true
  else Keyboard / Mouse
    App->>IS: onEvent(...)
  end
```

События окна (resize, focus) пока обрабатываются в `Application` пустыми телами — задел под swapchain/viewport.

---

## Главный цикл кадра

### Desktop (`DesktopApplicationHost`)

Порядок **фиксирован** и важен для корректного input (edge-триггеры):

```text
init()
loop:
  beginFrame()   // сброс edge-флагов кнопок, mouse delta/scroll за кадр
  input()        // poll событий ОС → события → InputSystem
  update()       // onUpdate() — читать wasActionPressed / isActionDown
  render()       // onRender() — позже: RHI + present
  endFrame()     // снова сброс edge-флагов
destroy()
```

### Web (`WebApplicationHost`)

Тот же порядок фаз, но цикл отдаёт Emscripten (`emscripten_set_main_loop_arg`). При `shouldClose` — отмена loop и `destroy`.

### Диаграмма одного кадра

```mermaid
flowchart LR
  BF[beginFrame]
  IN[input / poll]
  UP[update]
  RN[render]
  EF[endFrame]

  BF --> IN --> UP --> RN --> EF
```

---

## Система событий

- Namespace: **`event`**
- Тип: `event::Event` = `std::variant<…>` всех структур-событий (`engine/includes/engine/event/Event.h`).
- Диспетчеризация в `Application`: `std::visit` + перегрузки `onEvent(const ConcreteEvent&)`.

### Типы событий

| Событие | Назначение |
|---------|------------|
| `KeyboardButtonPressedEvent` / `Released` | Клавиши; у pressed есть `repeat` (SDL заполняет; GLFW — пока без repeat) |
| `MouseMovedEvent`, `MouseButton*`, `MouseScrolledEvent` | Мышь |
| `WindowResizedEvent` | Размер client area |
| `WindowFramebufferResizedEvent` | Размер framebuffer (DPI) — **для будущего swapchain** |
| `WindowClosedEvent` | Закрытие |
| `WindowFocusedEvent` / `UnfocusedEvent` | Фокус окна |

Добавление нового события:

1. Структура в соответствующем заголовке (`KeyboardEvent.h`, …).
2. Добавить в `std::variant` в `Event.h`.
3. `onEvent` в `Application.h` / `.cpp`.
4. Генерация в `GlfwWindow` / `Sdl3Window`.

---

## Система ввода

- Namespace: **`input`**
- **`InputSystem`** — фасад: события → `Keyboard` / `Mouse`, запросы по **action map**.

### Низкий уровень: `ButtonState`

Для каждой кнопки:

- `isDown()` — удерживается сейчас
- `wasPressed()` / `wasReleased()` — **только в текущем кадре** (между `beginFrame` и `endFrame` с учётом poll в `input()`)

`beginFrame` / `endFrame` у клавиатуры и мыши сбрасывают edge-флаги; события в `input()` снова выставляют `pressed`/`released`.

### Мышь

- `getPosition()`, `getDelta()` — delta накапливается за кадр; `_prevPosition` обновляется на каждое движение (корректно при нескольких `MouseMoved` за кадр).

### Высокий уровень: Action Map

| Класс | Роль |
|-------|------|
| `InputContext` | Именованный набор действий → привязки (клавиша или кнопка мыши) |
| `InputActionMap` | Несколько контекстов, один **активный**; запросы `isActionDown("Fire")` и т.д. |

Привязка — `std::variant<KeyboardBinding, MouseBinding>`. Несколько binding'ов на одно действие: достаточно **одного** сработавшего (логика OR в `InputActionMap::evaluate`).

### Пример (как в `sandbox/main.cpp`)

```cpp
void onInit() override {
  auto& map = getInputSystem().getInputActionMap();

  input::InputContext& gameplay = map.addContext("Gameplay");
  gameplay.addAction("Fire", input::MouseButton::Left);

  if (!map.setActiveContext("Gameplay")) {
    throw std::runtime_error("Active context not set");
  }
}

void onUpdate() override {
  auto& input = getInputSystem();

  if (input.wasActionPressed("Fire")) { /* один клик за кадр */ }
  if (input.isActionDown("Fire")) { /* удержание */ }
}
```

Прямой доступ к устройствам: `getInputSystem().getKeyboard()`, `getMouse()`.

---

## Конфигурация сборки (CMake)

Кэш-переменные в `engine/CMakeLists.txt` задают **одну** конфигурацию на сборку (не runtime).

| Переменная | Значения (пример) | Эффект |
|------------|-------------------|--------|
| `ENGINE_WINDOW_BACKEND` | `GLFW`, `SDL3`, `NATIVE` | Исходники окна + линковка vendor |
| `ENGINE_APPLICATION` | `DESKTOP`, `WEB`, `IOS`, `ANDROID` | Host + `ENGINE_APPLICATION_*` define |
| `ENGINE_PLATFORM` | `LINUX`, `WINDOWS`, `MACOS`, `BROWSER` | `ENGINE_PLATFORM_*` (напр. X11 hint на Linux) |
| `ENGINE_GRAPHICS_BACKEND` | `OPENGL`, `VULCAN`, … | **Пока только заготовка в CMake**, код RHI нет |

### Препроцессорные макросы (примеры)

- `ENGINE_WINDOW_BACKEND_GLFW` / `ENGINE_WINDOW_BACKEND_SDL3`
- `ENGINE_APPLICATION_DESKTOP` / `ENGINE_APPLICATION_WEB`
- `ENGINE_PLATFORM_LINUX`

Фабрики **`WindowFactory`** и **`ApplicationHostFactory`** используют **эти же** defines (не `__linux__` / `__EMSCRIPTEN__` отдельно от CMake), чтобы конфиг IDE совпадал с бинарником.

### GLFW vs SDL в коде окна

- **GLFW:** `GLFW_INCLUDE_NONE` — OpenGL/Vulkan заголовки не подтягиваются из окна (удобно для будущего Vulkan RHI).
- **Linux:** принудительно X11 (`glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11)` / SDL hint `x11`) — осознанный выбор на время разработки.

---

## Пространства имён

| Namespace | Содержимое |
|-----------|------------|
| `engine` | `Application`, `Window`, фабрики, host |
| `event` | Типы событий, `Event` |
| `input` | Клавиатура, мышь, `InputSystem`, action map |
| `platform` | `GlfwWindow`, `Sdl3Window`, `DesktopApplicationHost`, `WebApplicationHost` (implementation, не в public includes) |

Публичные заголовки лежат в `engine/includes`; реализации платформы — в `engine/src` (PRIVATE include).

---

## Сборка и запуск

Пример (Ninja, Linux):

```bash
cmake -S . -B build/linux-debug \
  -DCMAKE_BUILD_TYPE=Debug \
  -DENGINE_WINDOW_BACKEND=GLFW \
  -DENGINE_APPLICATION=DESKTOP \
  -DENGINE_PLATFORM=LINUX

cmake --build build/linux-debug
./build/linux-debug/sandbox/sandbox
```

Для **Web** нужны toolchain Emscripten и `-DENGINE_APPLICATION=WEB` (и согласованные window/platform). В `sandbox/CMakeLists.txt` для Emscripten выставляется суффикс `.html`.

CLion: конфигурации в `build/linux-debug`, `build/linux-release`.

---