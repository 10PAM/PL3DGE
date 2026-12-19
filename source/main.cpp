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
int main() {

	// Initialize PL3DGE
	if (!PL3DGE::Core().initialize(API::OPENGL, WindowedMode::WINDOWED, "PL3DGE")) {
		return -1;
	}

	// Initialize Neon Vista
	if (!NeonVista::Core().initialize()) {
		return -1;
	}
}