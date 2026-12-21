//
// Created by whitemaks on 21.12.2026.
//

#pragma once

#include <memory>

#include <engine/graphics/RenderContext.h>

namespace graphics {
	class RenderContextFactory {
	public:
		static std::unique_ptr<RenderContext> create();
	};
}