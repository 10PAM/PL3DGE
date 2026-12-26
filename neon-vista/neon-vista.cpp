/*
	Copyright 2026 - Piceno LLC

	About: Runs Neon Vista via PL3DGE
*/

#include <rendering/renderer.h>
#include <windowing/windowing.h>
#include <utilities/utilities.h>
#include <utilities/enums.h>
#include <initialize/initialize.h> // Neon Vista source
#include <GLFW/glfw3.h>
#include <cstdlib>

using namespace PL3DGE::Rendering;
using namespace PL3DGE::Utilities;

int main() {

	// Neon Vista's shader paths
	const char* vertexShaderPath = "source/rendering/shaders/vertexShader.glsl";
	const char* fragmentShaderPath = "source/rendering/shaders/fragmentShader.glsl";

	// Create rendering window
	PL3DGE::Windowing::GLFW::Window window = PL3DGE::Windowing::GLFW::Window();
	if (!window.initialize(API::OPENGL, WindowedMode::WINDOWED, 1920, 1080, "Neon Vista")) {
		return -1;
	}

	window.setWindowIcon("source/media/images/icons/pl3dge/PL3DGE_icon.png");

	// Create renderer
	PL3DGE::Rendering::Renderer renderer = PL3DGE::Rendering::Renderer();
	if (!renderer.initialize()) {
		return -1;
	}

	// Initialize Neon Vista's gameplay
	if (!NeonVista::Core().initialize()) {
		return -1;
	}

	// Cube
	float vertexPositions[108] = {
				-1.0f, 1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f,
				1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 1.0f, -1.0f,
				1.0f, -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f, -1.0f,
				1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f,
				1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
				-1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
				-1.0f, -1.0f, 1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f,
				-1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, 1.0f,
				-1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f,
				1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f,
				-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f,
				1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f
	};
	float* pointer_vertexPositions = vertexPositions;
	renderer.drawMesh(&pointer_vertexPositions);

	// Creates rendering manager using shader paths
	// renderer.initialize()
	renderer.moveCamera(0.0f, 0.0f, 420.0f);

	// Game Loop
	while (!glfwWindowShouldClose(window.getWindow())) {
		//renderer.render(getWindow(), glfwGetTime());
		glfwSwapBuffers(window.getWindow());
		glfwPollEvents();
	}

	// Deallocate Memory
	glfwDestroyWindow(window.getWindow());
	glfwTerminate();
	exit(EXIT_SUCCESS);
}