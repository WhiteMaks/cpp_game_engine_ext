//
// Created by whitemaks on 21.12.2026.
//

#include <platform/sdl3/Sdl3GraphicsSurface.h>

namespace platform {
	Sdl3GraphicsSurface::Sdl3GraphicsSurface(Sdl3Window& window) : _window(window), _sdlWindow(_window.getSdl3Window()), _hints(window.getDesc().hints) {
	}

	void Sdl3GraphicsSurface::init() {
		const graphics::NativeSurfaceDesc windowDesc = _window.getNativeSurfaceDesc();

		_desc.framebufferWidth = windowDesc.framebufferWidth;
		_desc.framebufferHeight = windowDesc.framebufferHeight;
		_desc.bindings = std::monostate{};
		_desc.windowSystem = graphics::NativeWindowSystem::Unknown;

		const SDL_PropertiesID properties = SDL_GetWindowProperties(_sdlWindow);

#if defined(ENGINE_PLATFORM_WINDOWS)
		void* hwnd = SDL_GetPointerProperty(
			properties,
			SDL_PROP_WINDOW_WIN32_HWND_POINTER,
			nullptr
		);

		_desc.windowSystem = graphics::NativeWindowSystem::Win32;
		_desc.bindings = graphics::Win32NativeHandles{
			.hwnd = hwnd,
		};
#elif defined(ENGINE_PLATFORM_LINUX)
		void* display = SDL_GetPointerProperty(
			properties,
			SDL_PROP_WINDOW_X11_DISPLAY_POINTER,
			nullptr
		);

		const Sint64 xWindow = SDL_GetNumberProperty(
			properties,
			SDL_PROP_WINDOW_X11_WINDOW_NUMBER,
			0
		);

		_desc.windowSystem = graphics::NativeWindowSystem::X11;
		_desc.bindings = graphics::X11NativeHandles{
			.display = display,
			.window = static_cast<std::uint64_t>(xWindow),
		};
#elif defined(ENGINE_PLATFORM_MACOS)
		void* cocoaWindow = SDL_GetPointerProperty(
			properties,
			SDL_PROP_WINDOW_COCOA_WINDOW_POINTER,
			nullptr
		);

		_desc.windowSystem = graphics::NativeWindowSystem::Cocoa;
		_desc.bindings = graphics::CocoaNativeHandles{
			.window = cocoaWindow,
		};
#endif
	}

	graphics::NativeSurfaceDesc Sdl3GraphicsSurface::desc() const {
		return _desc;
	}

	const graphics::GraphicsSurfaceHints& Sdl3GraphicsSurface::hints() const {
		return _hints;
	}

	bool Sdl3GraphicsSurface::isValid() const {
		return _sdlWindow != nullptr;
	}

	void Sdl3GraphicsSurface::setFramebufferSize(const std::uint32_t width, const std::uint32_t height) {
		_desc.framebufferWidth = width;
		_desc.framebufferHeight = height;
	}

	SDL_Window* Sdl3GraphicsSurface::sdlWindow() const noexcept {
		return _sdlWindow;
	}
}
