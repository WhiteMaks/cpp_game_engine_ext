//
// Created by whitemaks on 21.12.2026.
//

#include <platform/glfw/GlfwGraphicsSurface.h>
#include <platform/glfw/GlfwWindow.h>

#ifdef ENGINE_PLATFORM_WINDOWS
	#define GLFW_EXPOSE_NATIVE_WIN32
#elif ENGINE_PLATFORM_LINUX
	#define GLFW_EXPOSE_NATIVE_X11
#elif ENGINE_PLATFORM_MACOS
	#define GLFW_EXPOSE_NATIVE_COCOA
#endif

#include <GLFW/glfw3native.h>

namespace platform {
	GlfwGraphicsSurface::GlfwGraphicsSurface(GlfwWindow& window) : _window(window), _glfwWindow(window.getGlfwWindow()), _hints(window.getDesc().hints) {
	}

	void GlfwGraphicsSurface::init() {
		const graphics::NativeSurfaceDesc windowDesc = _window.getNativeSurfaceDesc();

		_desc.framebufferWidth = windowDesc.framebufferWidth;
		_desc.framebufferHeight = windowDesc.framebufferHeight;
		_desc.bindings = std::monostate{};
		_desc.windowSystem = graphics::NativeWindowSystem::Unknown;

#if defined(ENGINE_PLATFORM_WINDOWS)
		_desc.windowSystem = graphics::NativeWindowSystem::Win32;
		_desc.bindings = graphics::Win32NativeHandles{
			.hwnd = glfwGetWin32Window(window),
		};
#elif defined(ENGINE_PLATFORM_LINUX)
		_desc.windowSystem = graphics::NativeWindowSystem::X11;
		_desc.bindings = graphics::X11NativeHandles{
			.display = glfwGetX11Display(),
			.window = static_cast<std::uint64_t>(glfwGetX11Window(_glfwWindow)),
		};
#elif defined(ENGINE_PLATFORM_MACOS)
		_desc.windowSystem = graphics::NativeWindowSystem::Cocoa;
		_desc.bindings = graphics::CocoaNativeHandles{
			.window = glfwGetCocoaWindow(window),
		};
#endif
	}

	graphics::NativeSurfaceDesc GlfwGraphicsSurface::desc() const {
		return _desc;
	}

	const graphics::GraphicsSurfaceHints& GlfwGraphicsSurface::hints() const {
		return _hints;
	}

	bool GlfwGraphicsSurface::isValid() const {
		return _glfwWindow != nullptr;
	}

	void GlfwGraphicsSurface::setFramebufferSize(const std::uint32_t width, const std::uint32_t height) {
		_desc.framebufferWidth = width;
		_desc.framebufferHeight = height;
	}

	GLFWwindow* GlfwGraphicsSurface::glfwWindow() const noexcept {
		return _glfwWindow;
	}
}
