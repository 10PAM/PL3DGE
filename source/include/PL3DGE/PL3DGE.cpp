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


			if (!glfwInit()) {
				glfwTerminate();
				return -1;
			}

			glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
			glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
			glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

			GLFWwindow* window = glfwCreateWindow(600, 600, title.c_str() , NULL, NULL);
			if (!window) {
				glfwTerminate();
				return -1;
			}
			glfwMakeContextCurrent(window);

			if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
				std::cout << "GLAD initialization failed!" << std::endl;
				return -1;
			}
			glfwSwapInterval(1);

			// Initialize Window
			if (!Utils::init(window)) {
				glfwDestroyWindow(window);
				glfwTerminate();
				return -1;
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
