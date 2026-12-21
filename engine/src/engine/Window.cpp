//
// Created by whitemaks on 07.11.2026.
//

#include <engine/Window.h>

#include <utility>

namespace engine {
	Window::Window(WindowDesc desc) : _desc(std::move(desc)), _surfaceDesc() {
	}

	void Window::init() {
	}

	void Window::input() {
	}

	void Window::destroy() {
	}

	void Window::setEventCallback(EventCallback callback) {
		_eventCallback = std::move(callback);
	}

	void Window::setFramebufferSize(const std::uint32_t width, const std::uint32_t height) {
		_surfaceDesc.framebufferWidth = width;
		_surfaceDesc.framebufferHeight = height;
	}

	const WindowDesc& Window::getDesc() const noexcept {
		return _desc;
	}

	graphics::NativeSurfaceDesc Window::getNativeSurfaceDesc() const {
		return _surfaceDesc;
	}
}
