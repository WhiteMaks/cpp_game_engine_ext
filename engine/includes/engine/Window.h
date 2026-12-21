//
// Created by whitemaks on 07.11.2026.
//

#pragma once

#include <functional>
#include <string>
#include <cstdint>

#include <engine/event/Event.h>
#include <engine/graphics/GraphicsSurface.h>

namespace engine {
	struct WindowSize {
		std::uint32_t width;
		std::uint32_t height;
	};

	struct WindowDesc {
		std::string title;
		WindowSize size;

		graphics::GraphicsSurfaceHints hints;
	};

	using EventCallback = std::function<void(const event::Event&)>;

	class Window {
	protected:
		const WindowDesc _desc;

		EventCallback _eventCallback;
		graphics::NativeSurfaceDesc _surfaceDesc;

	public:
		explicit Window(WindowDesc desc);

		virtual ~Window() = default;

	public:
		virtual void init();

		virtual void input();

		virtual void destroy();

		void setEventCallback(EventCallback callback);

		void setFramebufferSize(std::uint32_t width, std::uint32_t height);

		[[nodiscard]] const WindowDesc& getDesc() const noexcept;

		[[nodiscard]] graphics::NativeSurfaceDesc getNativeSurfaceDesc() const;
	};
}
