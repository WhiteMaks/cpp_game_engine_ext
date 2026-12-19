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

		static void windowCloseCallback(GLFWwindow *window);

		static void windowSizeCallback(GLFWwindow *window, int width, int height);

		static void windowFrameBufferSizeCallback(GLFWwindow *window, int width, int height);

		static void windowFocusCallback(GLFWwindow *window, int focused);

		static void keyboardButtonCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

		static void mousePositionCallback(GLFWwindow* window, double xpos, double ypos);

		static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);

		static void mouseScrollCallback(GLFWwindow* window, double xoffset, double yoffset);

		static input::KeyboardButton toEngineKeyboard(int key);

		static input::MouseButton toEngineMouse(int key);

		// static input::MouseButton toEngineMouse(std::uint8_t button);
	};
}
