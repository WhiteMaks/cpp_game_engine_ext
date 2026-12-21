//
// Created by whitemaks on 21.12.2026.
//

#include <engine/graphics/RenderContext.h>

namespace graphics {
	void RenderContext::init(GraphicsSurface& surface) {
		_surface = &surface;
	}

	void RenderContext::destroy() {
		_surface = nullptr;
	}

	void RenderContext::onEvent(const event::WindowFramebufferResizedEvent &event) {
		_surface->setFramebufferSize(event.width, event.height);
	}
}