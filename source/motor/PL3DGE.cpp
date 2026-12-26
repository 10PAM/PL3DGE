#include <motor/PL3DGE.h>
#include <motor/configs.h>
#include <rendering/renderer.h>
#include <windowing/windowing.h>
#include <utilities/enums.h>

namespace PL3DGE {

	// Creates, links, and defines PL3DGE's required components
	bool Motor::initialize(API graphicsAPI, WindowedMode windowedMode, int resolutionX, int resolutionY, const char* title) {
		// PL3DGE's windowing
		window = PL3DGE::Windowing::GLFW::Window();
		if (!window.initialize(graphicsAPI, windowedMode, resolutionX, resolutionY, title)) {
			return false;
		}
		// PL3DGE's fallback window icon
		window.setWindowIcon("source/media/images/icons/pl3dge/PL3DGE_icon.png");
		// PL3DGE's renderer
		renderer = PL3DGE::Rendering::Renderer();
		if (!renderer.initialize(window.getWindow())) {
			return false;
		}
		return true;
	}

	// Executes PL3DGE's gameplay loop
	void Motor::run()
	{
		while (!window.shouldClose()) {
			renderer.render(window.time());
			window.swapBuffers();
			window.pollEvents();
		}
		this->destroy();
	}

	void Motor::destroy() {
		window.destroy();
	}
}