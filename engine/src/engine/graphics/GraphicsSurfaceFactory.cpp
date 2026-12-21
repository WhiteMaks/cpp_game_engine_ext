//
// Created by whitemaks on 21.12.2026.
//

#include <engine/graphics/GraphicsSurfaceFactory.h>

#ifdef ENGINE_WINDOW_BACKEND_GLFW
#include <platform/glfw/GlfwGraphicsSurface.h>
#include <platform/glfw/GlfwWindow.h>
#elif ENGINE_WINDOW_BACKEND_SDL3
#include <platform/sdl3/Sdl3GraphicsSurface.h>
#include <platform/sdl3/Sdl3Window.h>
#else
#error "Unsupported window backend"
#endif

namespace graphics {
	std::unique_ptr<GraphicsSurface> GraphicsSurfaceFactory::create(engine::Window& window) {
#ifdef ENGINE_WINDOW_BACKEND_GLFW
		return std::make_unique<platform::GlfwGraphicsSurface>(
			dynamic_cast<platform::GlfwWindow&>(window)
		);
#elif ENGINE_WINDOW_BACKEND_SDL3
		return std::make_unique<platform::Sdl3GraphicsSurface>(
			dynamic_cast<platform::Sdl3Window&>(window)
		);
#endif
	}
}