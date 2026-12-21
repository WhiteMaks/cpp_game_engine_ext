//
// Created by whitemaks on 21.12.2026.
//

#pragma once

#include <memory>

#include <engine/Window.h>
#include <engine/graphics/GraphicsSurface.h>

namespace graphics {
	class GraphicsSurfaceFactory {
	public:
		static std::unique_ptr<GraphicsSurface> create(engine::Window& window);
	};
}