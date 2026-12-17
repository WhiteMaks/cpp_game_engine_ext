//
// Created by whitemaks on 07.12.2026.
//

#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <engine/Window.h>

namespace platform {
	class GlfwWindow final : public engine::Window {
	private:
		GLFWwindow *_window;
		event::MouseMovedEvent _lastMouseMovedEvent{
			.x = 0,
			.y = 0
		};

	public:
		explicit GlfwWindow(const engine::WindowDesc &desc);

	public:
		void init() override;

		void input() override;

		void destroy() override;

	private:
		static const char* getGlfwError();

		static void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

		static void mousePositionCallback(GLFWwindow* window, double xpos, double ypos);

		static input::KeyboardButton toEngineKeyboard(int key);

		// static input::MouseButton toEngineMouse(std::uint8_t button);
	};
}
