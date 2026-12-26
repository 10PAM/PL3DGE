#include <windowing/windowing.h>
#include <utilities/utilities.h>
#include <utilities/enums.h>
#include <GLFW/glfw3.h>
// STB Image
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

// Win32 for window design handling
#ifdef _WIN32
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")
#endif
#include <Windows.h>

using namespace PL3DGE::Utilities;

namespace PL3DGE {
	namespace Windowing {
		namespace GLFW {

			Window::Window() {
				this->window = nullptr;
			}

			Window::~Window() {
				delete this->window;
			}

			bool Window::initialize(API renderAPI, WindowedMode WindowMode, int WindowResolutionX, int WindowResolutionY, const char* windowTitle) {

				// Sets up GLFW Window
				if (!glfwInit()) {
					glfwTerminate();
					return false;
				}

				glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
				glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
				glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

				//GLFWmonitor* monitor = glfwGetPrimaryMonitor();
				this->window = glfwCreateWindow(WindowResolutionX, WindowResolutionY, windowTitle, NULL, NULL);

				// Set Dark Window Bar
				#ifdef _WIN32
					HWND hwnd = glfwGetWin32Window(this->window);
					BOOL useDarkMode = TRUE;

					DwmSetWindowAttribute(hwnd, 20, &useDarkMode, sizeof(useDarkMode));

					COLORREF titleBarColor = 0x00000000;
					DwmSetWindowAttribute(hwnd, 35, &titleBarColor, sizeof(titleBarColor));
				#endif

				if (!getWindow()) {
					glfwTerminate();
					return false;
				}

				glfwMakeContextCurrent(getWindow());

				return true;
			}

			void Window::setWindowIcon(const char* iconPath) const {
				GLFWimage images[1];

				// Force 4 channels (RGBA) as required by GLFW
				images[0].pixels = stbi_load(iconPath, &images[0].width, &images[0].height, 0, 4);

				if (images[0].pixels) {
					glfwSetWindowIcon(this->window, 1, images);
					stbi_image_free(images[0].pixels);
				}
			}

			GLFWwindow* Window::getWindow() {
				return this->window;
			}
		}
	}
}