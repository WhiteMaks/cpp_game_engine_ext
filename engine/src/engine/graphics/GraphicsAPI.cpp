//
// Created by whitemaks on 20.12.2026.
//

#include <engine/graphics/GraphicsAPI.h>

namespace graphics {
	GraphicsAPI getDefaultGraphicsAPI() {
#ifdef ENGINE_GRAPHICS_BACKEND_OPENGL
		return GraphicsAPI::OPENGL;
#elif ENGINE_GRAPHICS_BACKEND_WEBGL
		return GraphicsAPI::WEBGL;
#elif ENGINE_GRAPHICS_BACKEND_VULKAN
		return GraphicsAPI::VULKAN;
#elif ENGINE_GRAPHICS_BACKEND_DIRECTX11
		return GraphicsAPI::DIRECTX11;
#elif ENGINE_GRAPHICS_BACKEND_DIRECTX12
		return GraphicsAPI::DIRECTX12;
#elif ENGINE_GRAPHICS_BACKEND_METAL
		return GraphicsAPI::METAL;
#else
#error "Unsupported graphics API"
#endif
	}
}
