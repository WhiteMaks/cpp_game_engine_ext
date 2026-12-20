//
// Created by whitemaks on 26.09.2026.
//

#include <memory>
#include <iostream>

#include <engine/WindowFactory.h>
#include <engine/Application.h>
#include <engine/ApplicationHost.h>
#include <engine/ApplicationHostFactory.h>

namespace {
	class SandboxApplication : public engine::Application {
	public:
		using Application::Application;

	protected:
		void onInit() override {
			input::InputActionMap& actionMap = getInputSystem().getInputActionMap();

			input::InputContext& gameplay = actionMap.addContext("Gameplay");

			gameplay.addAction(
				"Fire",
				input::MouseButton::Left
			);

			if (!actionMap.setActiveContext("Gameplay")) {
				throw std::runtime_error("Active context not set");
			}
		}

		void onUpdate() override {
			auto& input = getInputSystem();

			if (input.wasActionPressed("Fire")) {
				std::cout << "One click detected" << std::endl;
			}

			if (input.isActionDown("Fire")) {
				std::cout << "Pressed detected" << std::endl;
			}
		}

		void onRender() override {

		}

		void onDestroy() override {

		}
	};
}


int main() {
	const engine::WindowDesc window_desc = {
		.title = "First window",
		.size = {
			.width = 1280,
			.height = 720
		},
		.hints = {
			.api = graphics::getDefaultGraphicsAPI()
		}
	};

	SandboxApplication application(engine::WindowFactory::create(window_desc));

	const auto application_host =
		engine::ApplicationHostFactory::create(application);

	application_host->run();

	return 0;
}
