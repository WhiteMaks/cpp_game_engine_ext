//
// Created by whitemaks on 26.09.2026.
//

#pragma once

#include <memory>

#include <engine/Window.h>
#include <engine/input/InputSystem.h>
#include <engine/graphics/RenderContext.h>
#include <engine/graphics/GraphicsSurface.h>

namespace engine {
	class Application {
	private:
		const std::unique_ptr<Window> _window;

		std::unique_ptr<graphics::GraphicsSurface> _graphicsSurface;
		std::unique_ptr<graphics::RenderContext> _renderContext;

		input::InputSystem _inputSystem;

		bool _shouldClose;

	public:
		explicit Application(std::unique_ptr<Window> window);

		virtual ~Application();

	public:
		void init();

		void input();

		void update();

		void render();

		void destroy();

		void beginFrame();

		void endFrame();

		[[nodiscard]] bool shouldClose() const;

		[[nodiscard]] input::InputSystem& getInputSystem() noexcept;

		[[nodiscard]] const input::InputSystem& getInputSystem() const noexcept;

	protected:
		void virtual onInit();

		void virtual onUpdate();

		void virtual onRender();

		void virtual onDestroy();

	private:
		void onEvent(const event::Event& event);

		void onEvent(const event::WindowClosedEvent& event);

		void onEvent(const event::WindowResizedEvent& event);

		void onEvent(const event::WindowFramebufferResizedEvent& event);

		void onEvent(const event::WindowFocusedEvent& event);

		void onEvent(const event::WindowUnfocusedEvent& event);

		void onEvent(const event::KeyboardButtonPressedEvent& event);

		void onEvent(const event::KeyboardButtonReleasedEvent& event);

		void onEvent(const event::MouseMovedEvent& event);

		void onEvent(const event::MouseButtonPressedEvent& event);

		void onEvent(const event::MouseButtonReleasedEvent& event);

		void onEvent(const event::MouseScrolledEvent& event);
	};
}
