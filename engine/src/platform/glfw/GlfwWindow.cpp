//
// Created by whitemaks on 07.12.2026.
//

#include <stdexcept>

#include <platform/glfw/GlfwWindow.h>

namespace platform {
	GlfwWindow::GlfwWindow(const engine::WindowDesc &desc) : Window(desc), _window(nullptr) {

	}

	void GlfwWindow::init() {
#ifdef ENGINE_PLATFORM_LINUX
		glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
#endif

		switch (_desc.hints.api) {
			case graphics::VULKAN:
				glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
				break;

			case graphics::OPENGL:
				glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
				glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
				glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
				glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
				break;

			case graphics::METAL:
				glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
				break;

			default:
				throw std::runtime_error("Unknown graphics API");
		}

		if (!glfwInit()) {
			throw std::runtime_error(getGlfwError());
		}

		_window = glfwCreateWindow(
			static_cast<int>(_desc.size.width),
			static_cast<int>(_desc.size.height),
			_desc.title.c_str(),
			nullptr,
			nullptr
		);

		if (!_window) {
			glfwTerminate();
			throw std::runtime_error(getGlfwError());
		}

		glfwSetWindowUserPointer(_window, this);
		glfwSetKeyCallback(_window, keyboardButtonCallback);
		glfwSetCursorPosCallback(_window, mousePositionCallback);
		glfwSetMouseButtonCallback(_window, mouseButtonCallback);
		glfwSetScrollCallback(_window, mouseScrollCallback);
		glfwSetWindowCloseCallback(_window, windowCloseCallback);
		glfwSetWindowSizeCallback(_window, windowSizeCallback);
		glfwSetFramebufferSizeCallback(_window, windowFrameBufferSizeCallback);
		glfwSetWindowFocusCallback(_window, windowFocusCallback);

		int framebufferWidth;
		int framebufferHeight;
		glfwGetFramebufferSize(_window, &framebufferWidth, &framebufferHeight);
		setFramebufferSize(framebufferWidth, framebufferHeight);
	}

	void GlfwWindow::input() {
		glfwPollEvents();
	}

	void GlfwWindow::destroy() {
		if (_window) {
			glfwDestroyWindow(_window);
			_window = nullptr;
		}

		glfwTerminate();
	}

	GLFWwindow* GlfwWindow::getGlfwWindow() const noexcept {
		return _window;
	}

	const char* GlfwWindow::getGlfwError() {
		const char* description;
		glfwGetError(&description);
		return description;
	}

	void GlfwWindow::windowCloseCallback(GLFWwindow *window) {
		const auto* self = static_cast<GlfwWindow*>(glfwGetWindowUserPointer(window));

		if (!self) {
			return;
		}

		self->_eventCallback(event::WindowClosedEvent{});
	}

	void GlfwWindow::windowSizeCallback(GLFWwindow *window, const int width, const int height) {
		const auto* self = static_cast<GlfwWindow*>(glfwGetWindowUserPointer(window));

		if (!self) {
			return;
		}

		self->_eventCallback(event::WindowResizedEvent {
			.width = static_cast<std::uint32_t>(width),
			.height = static_cast<std::uint32_t>(height)
		});
	}

	void GlfwWindow::windowFrameBufferSizeCallback(GLFWwindow *window, const int width, const int height) {
		const auto* self = static_cast<GlfwWindow*>(glfwGetWindowUserPointer(window));

		if (!self) {
			return;
		}

		self->_eventCallback(event::WindowFramebufferResizedEvent {
			.width = static_cast<std::uint32_t>(width),
			.height = static_cast<std::uint32_t>(height)
		});
	}

	void GlfwWindow::windowFocusCallback(GLFWwindow *window, const int focused) {
		const auto* self = static_cast<GlfwWindow*>(glfwGetWindowUserPointer(window));

		if (!self) {
			return;
		}

		if (!focused) {
			self->_eventCallback(event::WindowUnfocusedEvent{});
			return;
		}

		self->_eventCallback(event::WindowFocusedEvent{});
	}

	void GlfwWindow::keyboardButtonCallback(GLFWwindow *window, const int key, int scancode, const int action, int mods) {
		const auto* self = static_cast<GlfwWindow*>(glfwGetWindowUserPointer(window));

		if (!self) {
			return;
		}

		switch (action) {
			case GLFW_PRESS:
				self->_eventCallback(event::KeyboardButtonPressedEvent{
					.button = toEngineKeyboard(key)
				});
				break;

			case GLFW_RELEASE:
				self->_eventCallback(event::KeyboardButtonReleasedEvent{
					.button = toEngineKeyboard(key)
				});
				break;

			default:
				break;
		}
	}

	void GlfwWindow::mousePositionCallback(GLFWwindow *window, const double xPos, const double yPos) {
		const auto* self = static_cast<GlfwWindow*>(glfwGetWindowUserPointer(window));

		if (!self) {
			return;
		}

		self->_eventCallback(event::MouseMovedEvent{
			.x = static_cast<float>(xPos),
			.y = static_cast<float>(yPos)
		});
	}

	void GlfwWindow::mouseButtonCallback(GLFWwindow *window, const int button, const int action, int mods) {
		const auto* self = static_cast<GlfwWindow*>(glfwGetWindowUserPointer(window));

		if (!self) {
			return;
		}

		switch (action) {
			case GLFW_PRESS:
				self->_eventCallback(event::MouseButtonPressedEvent {
					.button = toEngineMouse(button)
				});
				break;
			case GLFW_RELEASE:
				self->_eventCallback(event::MouseButtonReleasedEvent {
					.button = toEngineMouse(button)
				});
				break;

			default:
				break;
		}
	}

	void GlfwWindow::mouseScrollCallback(GLFWwindow *window, const double xOffset, const double yOffset) {
		const auto* self = static_cast<GlfwWindow*>(glfwGetWindowUserPointer(window));

		if (!self) {
			return;
		}

		self->_eventCallback(event::MouseScrolledEvent {
			.xOffset = static_cast<float>(xOffset),
			.yOffset = static_cast<float>(yOffset)
		});
	}

	input::KeyboardButton GlfwWindow::toEngineKeyboard(const int key) {
		switch (key) {
			case GLFW_KEY_A: return input::KeyboardButton::A;
			case GLFW_KEY_B: return input::KeyboardButton::B;
			case GLFW_KEY_C: return input::KeyboardButton::C;
			case GLFW_KEY_D: return input::KeyboardButton::D;
			case GLFW_KEY_E: return input::KeyboardButton::E;
			case GLFW_KEY_F: return input::KeyboardButton::F;
			case GLFW_KEY_G: return input::KeyboardButton::G;
			case GLFW_KEY_H: return input::KeyboardButton::H;
			case GLFW_KEY_I: return input::KeyboardButton::I;
			case GLFW_KEY_J: return input::KeyboardButton::J;
			case GLFW_KEY_K: return input::KeyboardButton::K;
			case GLFW_KEY_L: return input::KeyboardButton::L;
			case GLFW_KEY_M: return input::KeyboardButton::M;
			case GLFW_KEY_N: return input::KeyboardButton::N;
			case GLFW_KEY_O: return input::KeyboardButton::O;
			case GLFW_KEY_P: return input::KeyboardButton::P;
			case GLFW_KEY_Q: return input::KeyboardButton::Q;
			case GLFW_KEY_R: return input::KeyboardButton::R;
			case GLFW_KEY_S: return input::KeyboardButton::S;
			case GLFW_KEY_T: return input::KeyboardButton::T;
			case GLFW_KEY_U: return input::KeyboardButton::U;
			case GLFW_KEY_V: return input::KeyboardButton::V;
			case GLFW_KEY_W: return input::KeyboardButton::W;
			case GLFW_KEY_X: return input::KeyboardButton::X;
			case GLFW_KEY_Y: return input::KeyboardButton::Y;
			case GLFW_KEY_Z: return input::KeyboardButton::Z;

			case GLFW_KEY_1: return input::KeyboardButton::D1;
			case GLFW_KEY_2: return input::KeyboardButton::D2;
			case GLFW_KEY_3: return input::KeyboardButton::D3;
			case GLFW_KEY_4: return input::KeyboardButton::D4;
			case GLFW_KEY_5: return input::KeyboardButton::D5;
			case GLFW_KEY_6: return input::KeyboardButton::D6;
			case GLFW_KEY_7: return input::KeyboardButton::D7;
			case GLFW_KEY_8: return input::KeyboardButton::D8;
			case GLFW_KEY_9: return input::KeyboardButton::D9;
			case GLFW_KEY_0: return input::KeyboardButton::D0;

			case GLFW_KEY_F1: return input::KeyboardButton::F1;
			case GLFW_KEY_F2: return input::KeyboardButton::F2;
			case GLFW_KEY_F3: return input::KeyboardButton::F3;
			case GLFW_KEY_F4: return input::KeyboardButton::F4;
			case GLFW_KEY_F5: return input::KeyboardButton::F5;
			case GLFW_KEY_F6: return input::KeyboardButton::F6;
			case GLFW_KEY_F7: return input::KeyboardButton::F7;
			case GLFW_KEY_F8: return input::KeyboardButton::F8;
			case GLFW_KEY_F9: return input::KeyboardButton::F9;
			case GLFW_KEY_F10: return input::KeyboardButton::F10;
			case GLFW_KEY_F11: return input::KeyboardButton::F11;
			case GLFW_KEY_F12: return input::KeyboardButton::F12;
			case GLFW_KEY_F13: return input::KeyboardButton::F13;
			case GLFW_KEY_F14: return input::KeyboardButton::F14;
			case GLFW_KEY_F15: return input::KeyboardButton::F15;
			case GLFW_KEY_F16: return input::KeyboardButton::F16;
			case GLFW_KEY_F17: return input::KeyboardButton::F17;
			case GLFW_KEY_F18: return input::KeyboardButton::F18;
			case GLFW_KEY_F19: return input::KeyboardButton::F19;
			case GLFW_KEY_F20: return input::KeyboardButton::F20;
			case GLFW_KEY_F21: return input::KeyboardButton::F21;
			case GLFW_KEY_F22: return input::KeyboardButton::F22;
			case GLFW_KEY_F23: return input::KeyboardButton::F23;
			case GLFW_KEY_F24: return input::KeyboardButton::F24;

			case GLFW_KEY_GRAVE_ACCENT: return input::KeyboardButton::Grave;
			case GLFW_KEY_MINUS: return input::KeyboardButton::Minus;
			case GLFW_KEY_EQUAL: return input::KeyboardButton::Equal;
			case GLFW_KEY_LEFT_BRACKET: return input::KeyboardButton::LeftBracket;
			case GLFW_KEY_RIGHT_BRACKET: return input::KeyboardButton::RightBracket;
			case GLFW_KEY_BACKSLASH: return input::KeyboardButton::Backslash;
			case GLFW_KEY_SEMICOLON: return input::KeyboardButton::Semicolon;
			case GLFW_KEY_APOSTROPHE: return input::KeyboardButton::Apostrophe;
			case GLFW_KEY_COMMA: return input::KeyboardButton::Comma;
			case GLFW_KEY_PERIOD: return input::KeyboardButton::Period;
			case GLFW_KEY_SLASH: return input::KeyboardButton::Slash;

			case GLFW_KEY_LEFT_SHIFT: return input::KeyboardButton::LeftShift;
			case GLFW_KEY_RIGHT_SHIFT: return input::KeyboardButton::RightShift;
			case GLFW_KEY_LEFT_CONTROL: return input::KeyboardButton::LeftControl;
			case GLFW_KEY_RIGHT_CONTROL: return input::KeyboardButton::RightControl;
			case GLFW_KEY_LEFT_ALT: return input::KeyboardButton::LeftAlt;
			case GLFW_KEY_RIGHT_ALT: return input::KeyboardButton::RightAlt;
			case GLFW_KEY_LEFT_SUPER: return input::KeyboardButton::LeftSuper;
			case GLFW_KEY_RIGHT_SUPER: return input::KeyboardButton::RightSuper;

			case GLFW_KEY_SPACE: return input::KeyboardButton::Space;
			case GLFW_KEY_ESCAPE: return input::KeyboardButton::Escape;
			case GLFW_KEY_ENTER: return input::KeyboardButton::Enter;
			case GLFW_KEY_TAB: return input::KeyboardButton::Tab;
			case GLFW_KEY_BACKSPACE: return input::KeyboardButton::Backspace;
			case GLFW_KEY_CAPS_LOCK: return input::KeyboardButton::CapsLock;

			case GLFW_KEY_INSERT: return input::KeyboardButton::Insert;
			case GLFW_KEY_DELETE: return input::KeyboardButton::Delete;
			case GLFW_KEY_HOME: return input::KeyboardButton::Home;
			case GLFW_KEY_END: return input::KeyboardButton::End;
			case GLFW_KEY_PAGE_UP: return input::KeyboardButton::PageUp;
			case GLFW_KEY_PAGE_DOWN: return input::KeyboardButton::PageDown;

			case GLFW_KEY_UP: return input::KeyboardButton::Up;
			case GLFW_KEY_DOWN: return input::KeyboardButton::Down;
			case GLFW_KEY_LEFT: return input::KeyboardButton::Left;
			case GLFW_KEY_RIGHT: return input::KeyboardButton::Right;

			case GLFW_KEY_NUM_LOCK: return input::KeyboardButton::NumLock;
			case GLFW_KEY_KP_0: return input::KeyboardButton::Keypad0;
			case GLFW_KEY_KP_1: return input::KeyboardButton::Keypad1;
			case GLFW_KEY_KP_2: return input::KeyboardButton::Keypad2;
			case GLFW_KEY_KP_3: return input::KeyboardButton::Keypad3;
			case GLFW_KEY_KP_4: return input::KeyboardButton::Keypad4;
			case GLFW_KEY_KP_5: return input::KeyboardButton::Keypad5;
			case GLFW_KEY_KP_6: return input::KeyboardButton::Keypad6;
			case GLFW_KEY_KP_7: return input::KeyboardButton::Keypad7;
			case GLFW_KEY_KP_8: return input::KeyboardButton::Keypad8;
			case GLFW_KEY_KP_9: return input::KeyboardButton::Keypad9;
			case GLFW_KEY_KP_DECIMAL: return input::KeyboardButton::KeypadDecimal;
			case GLFW_KEY_KP_DIVIDE: return input::KeyboardButton::KeypadDivide;
			case GLFW_KEY_KP_MULTIPLY: return input::KeyboardButton::KeypadMultiply;
			case GLFW_KEY_KP_SUBTRACT: return input::KeyboardButton::KeypadSubtract;
			case GLFW_KEY_KP_ADD: return input::KeyboardButton::KeypadAdd;
			case GLFW_KEY_KP_ENTER: return input::KeyboardButton::KeypadEnter;
			case GLFW_KEY_KP_EQUAL: return input::KeyboardButton::KeypadEqual;

			case GLFW_KEY_PRINT_SCREEN: return input::KeyboardButton::PrintScreen;
			case GLFW_KEY_SCROLL_LOCK: return input::KeyboardButton::ScrollLock;
			case GLFW_KEY_PAUSE: return input::KeyboardButton::Pause;
			case GLFW_KEY_MENU: return input::KeyboardButton::Menu;

			default:
				return input::KeyboardButton::Unknown;
		}
	}

	input::MouseButton GlfwWindow::toEngineMouse(const int key) {
		switch (key) {
			case GLFW_MOUSE_BUTTON_LEFT: return input::MouseButton::Left;
			case GLFW_MOUSE_BUTTON_RIGHT: return input::MouseButton::Right;
			case GLFW_MOUSE_BUTTON_MIDDLE: return input::MouseButton::Middle;
			case GLFW_MOUSE_BUTTON_4: return input::MouseButton::Button4;
			case GLFW_MOUSE_BUTTON_5: return input::MouseButton::Button5;
			case GLFW_MOUSE_BUTTON_6: return input::MouseButton::Button6;
			case GLFW_MOUSE_BUTTON_7: return input::MouseButton::Button7;
			case GLFW_MOUSE_BUTTON_8: return input::MouseButton::Button8;

			default:
				return input::MouseButton::Unknown;
		}
	}
}
