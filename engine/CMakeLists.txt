set(ENGINE_PROJECT_NAME engine)

set(ENGINE_WINDOW_BACKEND "GLFW" CACHE STRING
		"Window backend (SDL3, GLFW, NATIVE)"
)

set_property(CACHE ENGINE_WINDOW_BACKEND PROPERTY STRINGS
		SDL3
		GLFW
		NATIVE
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
)

set(ENGINE_PRIVATE_PLATFORM_INCLUDES "")
set(ENGINE_PRIVATE_PLATFORM_SOURCES "")

if(EMSCRIPTEN)
	list(APPEND ENGINE_PRIVATE_PLATFORM_INCLUDES
			src/platform/web/WebApplicationHost.h
	)
	list(APPEND ENGINE_PRIVATE_PLATFORM_SOURCES
			src/platform/web/WebApplicationHost.cpp
	)
elseif(ANDROID)
	list(APPEND ENGINE_PRIVATE_PLATFORM_INCLUDES
			src/platform/android/AndroidApplicationHost.h
	)
	list(APPEND ENGINE_PRIVATE_PLATFORM_SOURCES
			src/platform/android/AndroidApplicationHost.cpp
	)
elseif(CMAKE_SYSTEM_NAME STREQUAL "iOS")
	list(APPEND ENGINE_PRIVATE_PLATFORM_INCLUDES
			src/platform/ios/IOSApplicationHost.h
	)
	list(APPEND ENGINE_PRIVATE_PLATFORM_SOURCES
			src/platform/ios/IOSApplicationHost.cpp
	)
elseif(WIN32 OR (APPLE AND NOT IOS) OR UNIX)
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
	)
	list(APPEND ENGINE_PRIVATE_PLATFORM_SOURCES
			src/platform/sdl3/Sdl3Window.cpp
	)
elseif(ENGINE_WINDOW_BACKEND STREQUAL "GLFW")
	list(APPEND ENGINE_PRIVATE_PLATFORM_INCLUDES
			src/platform/glfw/GlfwWindow.h
	)
	list(APPEND ENGINE_PRIVATE_PLATFORM_SOURCES
			src/platform/glfw/GlfwWindow.cpp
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
			${CMAKE_CURRENT_SOURCE_DIR}/../vendor/glfw
	)

	target_link_libraries(${ENGINE_PROJECT_NAME} PRIVATE
			glfw
	)
endif()

target_include_directories(${ENGINE_PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/includes)
target_include_directories(${ENGINE_PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)