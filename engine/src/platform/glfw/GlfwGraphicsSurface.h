//
// Created by whitemaks on 21.12.2026.
//

#pragma once

#include <GLFW/glfw3.h>

#include <platform/glfw/GlfwWindow.h>
#include <engine/graphics/GraphicsSurface.h>

namespace platform {
	class GlfwGraphicsSurface final : public graphics::GraphicsSurface {
	private:
		GlfwWindow& _window;
		GLFWwindow* _glfwWindow;

		graphics::NativeSurfaceDesc _desc;
		graphics::GraphicsSurfaceHints _hints;

	public:
		explicit GlfwGraphicsSurface(GlfwWindow& window);

		[[nodiscard]] graphics::NativeSurfaceDesc desc() const override;

		[[nodiscard]] const graphics::GraphicsSurfaceHints& hints() const override;

		[[nodiscard]] bool isValid() const override;

		void setFramebufferSize(std::uint32_t width, std::uint32_t height) override;

		[[nodiscard]] GLFWwindow* glfwWindow() const noexcept;

		static void fillNativeBindings(GLFWwindow* window, graphics::NativeSurfaceDesc& desc);
	};
}
