/*
	Copyright 2026 - Piceno LLC

	About: Runs Neon Vista via PL3DGE
*/

#include <motor/PL3DGE.h>
#include <utilities/enums.h>
#include <world/initialize/initialize.h> // Neon Vista source

int main() {
	// Initialize PL3DGE
	PL3DGE::Motor pl3dge = PL3DGE::Motor();
	if (!pl3dge.initialize(API::OPENGL, WindowedMode::WINDOWED, 1920, 1080, "Neon Vista")) {
		return -1;
	}

	// Initialize Neon Vista's gameplay
	if (!NeonVista::Core().initialize(&pl3dge)) {
		return -1;
	}

	// Define PL3DGE properties
	pl3dge.window.setWindowIcon("source/media/images/icons/neon-vista/neon-vista-icon.png");

	// Start game via PL3DGE
	pl3dge.run();
}