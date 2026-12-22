//
// Created by whitemaks on 21.12.2026.
//

#pragma once

#include <memory>

#include <engine/Window.h>
#include <engine/event/WindowEvent.h>
#include <engine/graphics/GraphicsSurface.h>


namespace graphics {
	class RenderContext {
	private:
		std::unique_ptr<GraphicsSurface> _surface;

	public:
		void init(engine::Window& window);

		void destroy();

		void onEvent(const event::WindowFramebufferResizedEvent &event);
	};
}
