//
// Created by whitemaks on 21.12.2026.
//

#include <platform/sdl3/Sdl3GraphicsSurface.h>

namespace platform {
	Sdl3GraphicsSurface::Sdl3GraphicsSurface(Sdl3Window& window) : _window(window), _sdlWindow(nullptr), _hints(window.getDesc().hints) {
		_sdlWindow = window.getSdl3Window();

		const graphics::NativeSurfaceDesc windowDesc = window.getNativeSurfaceDesc();
		_desc.framebufferWidth = windowDesc.framebufferWidth;
		_desc.framebufferHeight = windowDesc.framebufferHeight;

		fillNativeBindings(_sdlWindow, _desc);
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

	void Sdl3GraphicsSurface::fillNativeBindings(SDL_Window *window, graphics::NativeSurfaceDesc &desc) {
		desc.bindings = std::monostate{};
		desc.windowSystem = graphics::NativeWindowSystem::Unknown;

		const SDL_PropertiesID properties = SDL_GetWindowProperties(window);

#if defined(ENGINE_PLATFORM_WINDOWS)
		void* hwnd = SDL_GetPointerProperty(
			properties,
			SDL_PROP_WINDOW_WIN32_HWND_POINTER,
			nullptr
		);

		desc.windowSystem = graphics::NativeWindowSystem::Win32;
		desc.bindings = graphics::Win32NativeHandles{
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

		desc.windowSystem = graphics::NativeWindowSystem::X11;
		desc.bindings = graphics::X11NativeHandles{
			.display = display,
			.window = static_cast<std::uint64_t>(xWindow),
		};
#elif defined(ENGINE_PLATFORM_MACOS)
		void* cocoaWindow = SDL_GetPointerProperty(
			properties,
			SDL_PROP_WINDOW_COCOA_WINDOW_POINTER,
			nullptr
		);

		desc.windowSystem = graphics::NativeWindowSystem::Cocoa;
		desc.bindings = graphics::CocoaNativeHandles{
			.window = cocoaWindow,
		};
#endif
	}
}
