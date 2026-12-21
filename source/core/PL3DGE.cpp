#include <iostream>
#include <core/PL3DGE.h>
#include <utilities/utilities.h>
#include <utilities/enums.h>
#include <string>
#include <cstdlib>

// Initializes PL3DGE
using namespace PL3DGE::Utilities;

namespace PL3DGE {

	bool Core::initialize(API api, WindowedMode windowMode, const std::string& title) {

		// Sets up GLFW Window
		if (!glfwInit()) {
			glfwTerminate();
			return false;
		}

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		//GLFWmonitor* monitor = glfwGetPrimaryMonitor();

		GLFWwindow* window = glfwCreateWindow(1920, 1080, title.c_str(), NULL, NULL);

		// Set Dark Window Bar
		#ifdef _WIN32
				HWND hwnd = glfwGetWin32Window(window);
				BOOL useDarkMode = TRUE;

				DwmSetWindowAttribute(hwnd, 20, &useDarkMode, sizeof(useDarkMode));

				COLORREF titleBarColor = 0x00000000;
				DwmSetWindowAttribute(hwnd, 35, &titleBarColor, sizeof(titleBarColor));
		#endif

		if (!window) {
			glfwTerminate();
			return false;
		}

		// Sets the icon of the window
		PL3DGE::Utilities::setWindowIcon(window, "source/media/images/icons/pl3dge/PL3DGE_icon.png");
		glfwMakeContextCurrent(window);

		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
			std::cout << "GLAD initialization failed!" << std::endl;
			return false;
		}
		glfwSwapInterval(1);

		// Initialize Window
		if (!PL3DGE::Utilities::initializeWindow(window)) {
			glfwDestroyWindow(window);
			glfwTerminate();
			return false;
		}

		// Game Loop
		while (!glfwWindowShouldClose(window)) {
			PL3DGE::Utilities::display(window, glfwGetTime());
			glfwSwapBuffers(window);
			glfwPollEvents();
		}

		// Deallocate Memory
		glfwDestroyWindow(window);
		glfwTerminate();
		exit(EXIT_SUCCESS);

		return true;
	}
}