/*
	Copyright 2026 - Piceno LLC

	About: Runs Neon Vista via PL3DGE
*/

#include <rendering/renderer.h>
#include <windowing/windowing.h>
#include <utilities/utilities.h>
#include <utilities/enums.h>
#include <initialize/initialize.h> // Neon Vista source
#include <cstdlib>
#include <GLFW/glfw3.h>
#include <glad/glad.h>

using namespace PL3DGE::Rendering;
using namespace PL3DGE::Utilities;

int main() {

	// Create rendering window
	PL3DGE::Windowing::GLFW::Window window = PL3DGE::Windowing::GLFW::Window();
	if (!window.initialize(API::OPENGL, WindowedMode::WINDOWED, 1920, 1080, "Neon Vista")) {
		return -1;
	}

	// Initialize Neon Vista's gameplay
	if (!NeonVista::Core().initialize()) {
		return -1;
	}

	// Neon Vista's shader paths
	const char* vertexShaderPath = "source/rendering/shaders/vertShader.glsl";
	const char* fragmentShaderPath = "source/rendering/shaders/fragShader.glsl";

	window.setWindowIcon(window.getWindow(), "source/media/images/icons/pl3dge/PL3DGE_icon.png");
	glfwMakeContextCurrent(window.getWindow());

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		PL3DGE::Utilities::Logger::outLog("GLAD initialization failed!");
		return false;
	}

	glfwSwapInterval(1);

	// Creates rendering manager using shader paths
	ShaderManager* shaderProgram = PL3DGE::Rendering::ShaderManager().initialize(vertexShaderPath, fragmentShaderPath);

	// Game Loop
	while (!glfwWindowShouldClose(window.getWindow())) {
		shaderProgram->render(window.getWindow(), glfwGetTime());
		glfwSwapBuffers(window.getWindow());
		glfwPollEvents();
	}

	// Deallocate Memory
	glfwDestroyWindow(window.getWindow());
	glfwTerminate();
	exit(EXIT_SUCCESS);
}