//
// Created by whitemaks on 21.12.2026.
//

#include <engine/graphics/RenderContext.h>
#include <engine/graphics/GraphicsSurfaceFactory.h>

namespace graphics {
	void RenderContext::init(engine::Window& window) {
		_surface = GraphicsSurfaceFactory::create(window);
		_surface->init();
	}

	void RenderContext::destroy() {
		_surface = nullptr;
	}

	void RenderContext::onEvent(const event::WindowFramebufferResizedEvent &event) {
		_surface->setFramebufferSize(event.width, event.height);
	}
}
