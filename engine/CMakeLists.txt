set(ENGINE_PROJECT_NAME engine)

set(ENGINE_WINDOW_BACKEND "GLFW" CACHE STRING
		"Window backend (SDL3, GLFW, NATIVE)"
)

set(ENGINE_APPLICATION "DESKTOP" CACHE STRING
		"Application (DESKTOP, WEB, IOS, ANDROID)"
)

set(ENGINE_PLATFORM "LINUX" CACHE STRING
		"Platform (LINUX, WINDOWS, MACOS, BROWSER)"
)

set(ENGINE_GRAPHICS_BACKEND "OPENGL" CACHE STRING
		"Graphics backend (OPENGL, WEBGL, VULKAN, DIRECTX11, DIRECTX12, METAL)"
)

set_property(CACHE ENGINE_WINDOW_BACKEND PROPERTY STRINGS
		SDL3
		GLFW
		NATIVE
)

set_property(CACHE ENGINE_APPLICATION PROPERTY STRINGS
		DESKTOP
		WEB
		IOS
		ANDROID
)

set_property(CACHE ENGINE_PLATFORM PROPERTY STRINGS
		LINUX
		WINDOWS
		MACOS
		BROWSER
)

set_property(CACHE ENGINE_GRAPHICS_BACKEND PROPERTY STRINGS
		OPENGL
		WEBGL
		VULKAN
		DIRECTX11
		DIRECTX12
		METAL
)

set(ENGINE_PUBLIC_INCLUDES
		includes/engine/Window.h
		includes/engine/WindowFactory.h
		includes/engine/Application.h
		includes/engine/ApplicationHost.h
		includes/engine/ApplicationHostFactory.h

		includes/engine/input/Keyboard.h
		includes/engine/input/Mouse.h
		includes/engine/input/ButtonState.h
		includes/engine/input/InputSystem.h
		includes/engine/input/InputContext.h
		includes/engine/input/InputActionMap.h

		includes/engine/event/Event.h
		includes/engine/event/KeyboardEvent.h
		includes/engine/event/MouseEvent.h
		includes/engine/event/WindowEvent.h

		includes/engine/graphics/GraphicsAPI.h
		includes/engine/graphics/GraphicsSurface.h
		includes/engine/graphics/GraphicsSurfaceFactory.h
		includes/engine/graphics/RenderContext.h
		includes/engine/graphics/RenderContextFactory.h
)

set(ENGINE_PRIVATE_INCLUDES
		""
)

set(ENGINE_PRIVATE_SOURCES
		src/engine/Window.cpp
		src/engine/WindowFactory.cpp
		src/engine/Application.cpp
		src/engine/ApplicationHost.cpp
		src/engine/ApplicationHostFactory.cpp

		src/engine/input/Keyboard.cpp
		src/engine/input/Mouse.cpp
		src/engine/input/ButtonState.cpp
		src/engine/input/InputSystem.cpp
		src/engine/input/InputContext.cpp
		src/engine/input/InputActionMap.cpp

		src/engine/event/Event.cpp
		src/engine/event/KeyboardEvent.cpp
		src/engine/event/MouseEvent.cpp
		src/engine/event/WindowEvent.cpp

		src/engine/graphics/GraphicsAPI.cpp
		src/engine/graphics/GraphicsSurfaceFactory.cpp
		src/engine/graphics/RenderContext.cpp
		src/engine/graphics/RenderContextFactory.cpp
)

set(ENGINE_PRIVATE_PLATFORM_INCLUDES "")
set(ENGINE_PRIVATE_PLATFORM_SOURCES "")

if(ENGINE_APPLICATION STREQUAL "WEB")
	list(APPEND ENGINE_PRIVATE_PLATFORM_INCLUDES
			src/platform/web/WebApplicationHost.h
	)
	list(APPEND ENGINE_PRIVATE_PLATFORM_SOURCES
			src/platform/web/WebApplicationHost.cpp
	)
elseif(ENGINE_APPLICATION STREQUAL "ANDROID")
	list(APPEND ENGINE_PRIVATE_PLATFORM_INCLUDES
			src/platform/android/AndroidApplicationHost.h
	)
	list(APPEND ENGINE_PRIVATE_PLATFORM_SOURCES
			src/platform/android/AndroidApplicationHost.cpp
	)
elseif(ENGINE_APPLICATION STREQUAL "iOS")
	list(APPEND ENGINE_PRIVATE_PLATFORM_INCLUDES
			src/platform/ios/IOSApplicationHost.h
	)
	list(APPEND ENGINE_PRIVATE_PLATFORM_SOURCES
			src/platform/ios/IOSApplicationHost.cpp
	)
elseif(ENGINE_APPLICATION STREQUAL "DESKTOP")
	list(APPEND ENGINE_PRIVATE_PLATFORM_INCLUDES
			src/platform/desktop/DesktopApplicationHost.h
	)
	list(APPEND ENGINE_PRIVATE_PLATFORM_SOURCES
			src/platform/desktop/DesktopApplicationHost.cpp
	)
endif()

if(ENGINE_WINDOW_BACKEND STREQUAL "SDL3")
	list(APPEND ENGINE_PRIVATE_PLATFORM_INCLUDES
			src/platform/sdl3/Sdl3Window.h
			src/platform/sdl3/Sdl3GraphicsSurface.h
	)
	list(APPEND ENGINE_PRIVATE_PLATFORM_SOURCES
			src/platform/sdl3/Sdl3Window.cpp
			src/platform/sdl3/Sdl3GraphicsSurface.cpp
	)
elseif(ENGINE_WINDOW_BACKEND STREQUAL "GLFW")
	list(APPEND ENGINE_PRIVATE_PLATFORM_INCLUDES
			src/platform/glfw/GlfwWindow.h
			src/platform/glfw/GlfwGraphicsSurface.h
	)
	list(APPEND ENGINE_PRIVATE_PLATFORM_SOURCES
			src/platform/glfw/GlfwWindow.cpp
			src/platform/glfw/GlfwGraphicsSurface.cpp
	)
endif()

set(ENGINE_ALL_SOURCES
		${ENGINE_PUBLIC_INCLUDES}

		${ENGINE_PRIVATE_INCLUDES}
		${ENGINE_PRIVATE_SOURCES}

		${ENGINE_PRIVATE_PLATFORM_INCLUDES}
		${ENGINE_PRIVATE_PLATFORM_SOURCES}
)

add_library(${ENGINE_PROJECT_NAME} STATIC
		${ENGINE_ALL_SOURCES}
)

target_compile_features(${ENGINE_PROJECT_NAME} PUBLIC cxx_std_23)

if(ENGINE_APPLICATION STREQUAL "WEB")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_APPLICATION_WEB
	)
elseif(ENGINE_APPLICATION STREQUAL "ANDROID")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_APPLICATION_ANDROID
	)
elseif(ENGINE_APPLICATION STREQUAL "iOS")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_APPLICATION_IOS
	)
elseif(ENGINE_APPLICATION STREQUAL "DESKTOP")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_APPLICATION_DESKTOP
	)
endif()

if(ENGINE_PLATFORM STREQUAL "LINUX")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_PLATFORM_LINUX
	)
elseif(ENGINE_PLATFORM STREQUAL "WINDOWS")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_PLATFORM_WINDOWS
	)
elseif(ENGINE_PLATFORM STREQUAL "MACOS")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_PLATFORM_MACOS
	)
elseif(ENGINE_PLATFORM STREQUAL "BROWSER")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_PLATFORM_BROWSER
	)
endif()

if(ENGINE_GRAPHICS_BACKEND STREQUAL "OPENGL")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_GRAPHICS_BACKEND_OPENGL
	)
elseif(ENGINE_GRAPHICS_BACKEND STREQUAL "WEBGL")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_GRAPHICS_BACKEND_WEBGL
	)
elseif(ENGINE_GRAPHICS_BACKEND STREQUAL "VULKAN")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_GRAPHICS_BACKEND_VULKAN
	)
elseif(ENGINE_GRAPHICS_BACKEND STREQUAL "DIRECTX11")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_GRAPHICS_BACKEND_DIRECTX11
	)
elseif(ENGINE_GRAPHICS_BACKEND STREQUAL "DIRECTX12")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_GRAPHICS_BACKEND_DIRECTX12
	)
elseif(ENGINE_GRAPHICS_BACKEND STREQUAL "METAL")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_GRAPHICS_BACKEND_METAL
	)
endif()

if(ENGINE_WINDOW_BACKEND STREQUAL "SDL3")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_WINDOW_BACKEND_SDL3
	)

	set(SDL_TESTS OFF CACHE BOOL "" FORCE)
	set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
	set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
	set(SDL_INSTALL OFF CACHE BOOL "" FORCE)

	add_subdirectory(
			${CMAKE_CURRENT_SOURCE_DIR}/../.vendor/sdl3
			${CMAKE_CURRENT_BINARY_DIR}/.vendor/sdl3
			EXCLUDE_FROM_ALL
	)

	target_link_libraries(${ENGINE_PROJECT_NAME} PRIVATE
			SDL3::SDL3
	)
elseif(ENGINE_WINDOW_BACKEND STREQUAL "GLFW")
	target_compile_definitions(${ENGINE_PROJECT_NAME} PRIVATE
			ENGINE_WINDOW_BACKEND_GLFW
	)

	set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
	set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
	set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
	set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

	add_subdirectory(
			${CMAKE_CURRENT_SOURCE_DIR}/../.vendor/glfw
			${CMAKE_CURRENT_BINARY_DIR}/.vendor/glfw
			EXCLUDE_FROM_ALL
	)

	target_link_libraries(${ENGINE_PROJECT_NAME} PRIVATE
			glfw
	)
endif()

target_include_directories(${ENGINE_PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/includes)
target_include_directories(${ENGINE_PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)