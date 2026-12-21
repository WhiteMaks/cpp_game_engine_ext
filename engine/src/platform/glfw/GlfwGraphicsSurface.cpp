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
	GlfwGraphicsSurface::GlfwGraphicsSurface(GlfwWindow& window) : _window(window), _glfwWindow(nullptr), _hints(window.getDesc().hints) {
		_glfwWindow = window.getGlfwWindow();

		const graphics::NativeSurfaceDesc windowDesc = window.getNativeSurfaceDesc();
		_desc.framebufferWidth = windowDesc.framebufferWidth;
		_desc.framebufferHeight = windowDesc.framebufferHeight;

		fillNativeBindings(_glfwWindow, _desc);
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

	void GlfwGraphicsSurface::fillNativeBindings(GLFWwindow *window, graphics::NativeSurfaceDesc &desc) {
		desc.bindings = std::monostate{};
		desc.windowSystem = graphics::NativeWindowSystem::Unknown;

#if defined(ENGINE_PLATFORM_WINDOWS)
		desc.windowSystem = graphics::NativeWindowSystem::Win32;
		desc.bindings = graphics::Win32NativeHandles{
			.hwnd = glfwGetWin32Window(window),
		};
#elif defined(ENGINE_PLATFORM_LINUX)
		desc.windowSystem = graphics::NativeWindowSystem::X11;
		desc.bindings = graphics::X11NativeHandles{
			.display = glfwGetX11Display(),
			.window = static_cast<std::uint64_t>(glfwGetX11Window(window)),
		};
#elif defined(ENGINE_PLATFORM_MACOS)
		desc.windowSystem = graphics::NativeWindowSystem::Cocoa;
		desc.bindings = graphics::CocoaNativeHandles{
			.window = glfwGetCocoaWindow(window),
		};
#endif
	}
}
