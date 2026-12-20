//
// Created by whitemaks on 20.12.2026.
//

#pragma once

#include <engine/graphics/GraphicsAPI.h>

#include <cstdint>

namespace graphics {
	struct NativeSurfaceDesc {
		std::uint32_t framebufferWidth;
		std::uint32_t framebufferHeight;
	};

	struct GraphicsSurfaceHints {
		GraphicsAPI api;

		bool vsync;
		bool srgb;
		std::uint32_t msaa;
	};

	class GraphicsSurface {

	};
}