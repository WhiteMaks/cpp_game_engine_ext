//
// Created by whitemaks on 20.12.2026.
//

#pragma once

namespace graphics {
	enum GraphicsAPI {
		OPENGL,
		WEBGL,
		VULKAN,
		DIRECTX11,
		DIRECTX12,
		METAL,
	};

	GraphicsAPI getDefaultGraphicsAPI();
}