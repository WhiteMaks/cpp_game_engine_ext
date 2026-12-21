//
// Created by whitemaks on 21.12.2026.
//

#pragma once

#include <engine/event/WindowEvent.h>
#include <engine/graphics/GraphicsSurface.h>

namespace graphics {
	class RenderContext {
	private:
		GraphicsSurface* _surface = nullptr;

	public:
		void init(GraphicsSurface& surface);

		void destroy();

		void onEvent(const event::WindowFramebufferResizedEvent &event);
	};
}
