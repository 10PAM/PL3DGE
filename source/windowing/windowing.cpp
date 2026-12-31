#include <windowing/windowing.h>
#include <utilities/enums.h>
#include <GLFW/glfw3.h>
#include <GLM/glm.hpp>
#include <GLM/fwd.hpp>
#include <GLM/detail/qualifier.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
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

namespace PL3DGE {
	namespace Windowing {
		namespace GLFW {

			// Initialize GLFW window
			bool Window::initialize(API renderAPI, WindowedMode windowMode, int WindowResolutionX, int WindowResolutionY, const char* windowTitle) {

				// Sets up GLFW Window
				if (!glfwInit()) {
					glfwTerminate();
					return false;
				}

				if (renderAPI == API::OPENGL) {
					glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
					glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
					glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
				}
				else if (renderAPI == API::VULKAN) {
					glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
				}

				GLFWmonitor* monitor = NULL;
				if (windowMode == WindowedMode::FULLSCREEN) {
					monitor = glfwGetPrimaryMonitor();
				}
				this->window = glfwCreateWindow(WindowResolutionX, WindowResolutionY, windowTitle, monitor, NULL);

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

				glfwSetWindowUserPointer(getWindow(), this);

				glfwSetWindowSizeCallback(window, [](GLFWwindow* win, int width, int height) {
					auto* window = static_cast<Window*>(glfwGetWindowUserPointer(win));
					if (window) {
						window->aspect = (float)width / (float)height;
						window->pMat = glm::perspective(1.0472f, window->aspect, 0.1f, 1000.0f);
					}
				});

				glfwSetFramebufferSizeCallback(window, [](GLFWwindow* win, int width, int height) {
					glViewport(0, 0, width, height);
				});
				return true;
			}

			// Set GLFW window's icon
			void Window::setWindowIcon(const char* iconPath) const {
				GLFWimage images[1];

				// Force 4 channels (RGBA) as required by GLFW
				images[0].pixels = stbi_load(iconPath, &images[0].width, &images[0].height, 0, 4);

				if (images[0].pixels) {
					glfwSetWindowIcon(this->window, 1, images);
					stbi_image_free(images[0].pixels);
				}
			}

			// GLFW window reference
			GLFWwindow* Window::getWindow() {
				return this->window;
			}

			// Gets GLFW frame buffer size
			void Window::getFrameBufferSize(int* width, int* height)
			{
				glfwGetFramebufferSize(this->window, width, height);
			}

			// GLFW window closing checker
			int Window::shouldClose()
			{
				return glfwWindowShouldClose(this->window);
			}

			// GLFW window swap buffers method
			void Window::swapBuffers() {
				glfwSwapBuffers(this->window);
			}

			// GLFW window event polling
			void Window::pollEvents() {
				glfwPollEvents();
			}

			// GLFW window time context
			double Window::time() {
				return glfwGetTime();
			}

			// Destroys GLFW window and terminates GLFW
			void Window::destroy() {
				if (this->window != nullptr) {
					glfwDestroyWindow(this->window);
				}
				glfwTerminate();
			}
		}
	}
}