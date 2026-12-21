//
// Created by whitemaks on 21.12.2026.
//

#pragma once

#include <SDL3/SDL.h>

#include <platform/sdl3/Sdl3Window.h>
#include <engine/graphics/GraphicsSurface.h>

namespace platform {
	class Sdl3GraphicsSurface final : public graphics::GraphicsSurface {
	private:
		Sdl3Window& _window;
		SDL_Window* _sdlWindow;

		graphics::NativeSurfaceDesc _desc;
		graphics::GraphicsSurfaceHints _hints;

	public:
		explicit Sdl3GraphicsSurface(Sdl3Window& window);

		[[nodiscard]] graphics::NativeSurfaceDesc desc() const override;

		[[nodiscard]] const graphics::GraphicsSurfaceHints& hints() const override;

		[[nodiscard]] bool isValid() const override;

		void setFramebufferSize(std::uint32_t width, std::uint32_t height) override;

		[[nodiscard]] SDL_Window* sdlWindow() const noexcept;

		static void fillNativeBindings(SDL_Window* window, graphics::NativeSurfaceDesc& desc);
	};
}