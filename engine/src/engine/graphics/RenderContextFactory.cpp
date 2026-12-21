//
// Created by whitemaks on 21.12.2026.
//

#include <engine/graphics/RenderContextFactory.h>

namespace graphics {
	std::unique_ptr<RenderContext> RenderContextFactory::create() {
		return std::make_unique<RenderContext>();
	}
}
