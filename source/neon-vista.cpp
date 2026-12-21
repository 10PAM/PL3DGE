/*
	Copyright 2026 - Piceno LLC

	About: Runs Neon Vista via PL3DGE
*/

#include <core/PL3DGE.h>
#include <utilities/enums.h>

// Game (Neon Vista)
#include <initialize/initialize.h>

// Method of Entry 
using namespace PL3DGE;
int main() {

	// Initialize PL3DGE with Neon Vista settings
	if (!PL3DGE::Core().initialize(API::OPENGL, WindowedMode::WINDOWED, "Neon Vista")) {
		return -1;
	}

	// Initialize Neon Vista
	if (!NeonVista::Core().initialize()) {
		return -1;
	}
}