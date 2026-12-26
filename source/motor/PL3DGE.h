#pragma once
#include <rendering/renderer.h>
#include <windowing/windowing.h>
#include <utilities/enums.h>

namespace PL3DGE {
	// PL3DGE's engine block
	// Contains all of PL3DGE's engine components
	class Motor {
	public:
		// Initializes PL3DGE using API, Windowed Mode, Window Resolution X, Window Resolution Y, and Window Title
		bool initialize(API graphicsAPI, WindowedMode windowedMode, int resolutionX, int resolutionY, const char* title);
		// runs PL3DGE's core logic
		void run();
		// destroy's PL3DGE's components
		void destroy();

		// Window component reference
		PL3DGE::Windowing::GLFW::Window window;
		// Rendering component reference
		PL3DGE::Rendering::Renderer renderer;
	};
}