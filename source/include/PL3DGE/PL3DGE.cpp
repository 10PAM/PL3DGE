#include <PL3DGE/PL3DGE.h>
#include <PL3DGE/common/enums.h>
#include <string>
#include <utils/utils.h>
#include <iostream>

// Initializes PL3DGE
namespace PL3DGE {

	API graphicsAPI = API::UNDEFINED;
	std::string windowTitle;
	int windowTargetWidth = 0;
	int windowTargetHeight = 0;

	namespace Core {
		// Returns true if initialized; false otherwise
		bool initialize(API api, WindowedMode windowMode, const std::string& title) {
			graphicsAPI = api;
			windowTitle = title;

			// Sets up GLFW Window
			if (!glfwInit()) {
				glfwTerminate();
				return false;
			}

			glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
			glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
			glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

			GLFWwindow* window = glfwCreateWindow(600, 600, title.c_str(), NULL, NULL);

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
			// Sets the Icon of the Window
			Utils::setWindowIcon(window, "source/media/images/icons/pl3dge/PL3DGE_icon.png");
			glfwMakeContextCurrent(window);

			if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
				std::cout << "GLAD initialization failed!" << std::endl;
				return false;
			}
			glfwSwapInterval(1);

			// Initialize Window
			if (!Utils::init(window)) {
				glfwDestroyWindow(window);
				glfwTerminate();
				return false;
			}

			// Game Loop
			while (!glfwWindowShouldClose(window)) {
				Utils::display(window, glfwGetTime());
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
}
