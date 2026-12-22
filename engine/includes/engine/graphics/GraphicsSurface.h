//
// Created by whitemaks on 20.12.2026.
//

#pragma once

#include <cstdint>
#include <variant>

#include <engine/graphics/GraphicsAPI.h>

namespace graphics {
	enum class NativeWindowSystem : std::uint8_t {
		Unknown,
		Win32,
		X11,
		Cocoa,
	};

	struct Win32NativeHandles {
		void* hwnd = nullptr;
	};

	struct X11NativeHandles {
		void* display = nullptr;
		std::uint64_t window = 0;
	};

	struct CocoaNativeHandles {
		void* window = nullptr;
	};

	using NativeSurfaceBindings = std::variant<
		std::monostate,
		Win32NativeHandles,
		X11NativeHandles,
		CocoaNativeHandles
	>;

	struct NativeSurfaceDesc {
		std::uint32_t framebufferWidth = 0;
		std::uint32_t framebufferHeight = 0;

		NativeWindowSystem windowSystem = NativeWindowSystem::Unknown;
		NativeSurfaceBindings bindings{};
	};

	struct GraphicsSurfaceHints {
		GraphicsAPI api;

		bool vsync;
		bool srgb;
		std::uint32_t msaa;
	};

	class GraphicsSurface {
	public:
		virtual ~GraphicsSurface() = default;

		virtual void init() = 0;

		[[nodiscard]] virtual NativeSurfaceDesc desc() const = 0;

		[[nodiscard]] virtual const GraphicsSurfaceHints& hints() const = 0;

		[[nodiscard]] virtual bool isValid() const = 0;

		virtual void setFramebufferSize(std::uint32_t width, std::uint32_t height) = 0;
	};
}