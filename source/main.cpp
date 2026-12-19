#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <fstream>
#include <cstdlib>
#include <cmath>
#include <PL3DGE/PL3DGE.h>
#include <PL3DGE/common/enums.h>

// Game (Neon Vista)
#include <initialize/initialize.h>

// Method of Entry 
// TODO: Replace cout with proper logging
int main() {

	// Initialize PL3DGE
	if (!PL3DGE::Core::initialize(API::OPENGL, WindowedMode::WINDOWED, "PL3DGE")) {
		return -1;
	}

	if (!NeonVista().initialize()) {
		return -1;
	}


	/* Game Initialization
	if (!NeonVista::initialize()) {
		return -1;
	}

	// Program loop
	while (PL3DGE::Core::WindowIsOpen()) {
		ProfilerCPUFrame();

		PL3DGE::Core::BeginFrame();

		NeonVista::BeginFrame();
		NeonVista::Update();
		NeonVista::Render();
		NeonVista::EndFrame();

		PL3DGE::Core::EndFrame();
	}

	// Clean
	NeonVista::Clean();
	Pl3DGE::Core::Clean();

	return 0;
	*/

	// Rendering
}