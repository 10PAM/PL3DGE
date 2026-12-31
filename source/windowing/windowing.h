#pragma once
#include <utilities/enums.h>
#include <GLFW/glfw3.h>
#include <GLM/glm.hpp>
namespace PL3DGE {
	namespace Windowing {
		namespace GLFW {
			class Window {
			public:
				// PL3DGE window reference
				GLFWwindow* window;
				// Initialize GLFW window
				bool initialize(API renderAPI, WindowedMode WindowMode, int WindowResolutionX, int WindowResolutionY, const char* windowTitle);
				// Set GLFW window's icon
				void setWindowIcon(const char* iconPath) const;
				// Buffer Width, Buffer Height
				int width, height;
				// Aspect ratio
				float aspect;
				// Perspective matrix
				glm::mat4 pMat;
				// GLFW window reference
				GLFWwindow* getWindow();
				//GLFW window frame buffer size getter
				void getFrameBufferSize(int* width, int* height);
				// GLFW window closing checker
				int shouldClose();
				// GLFW window swap buffers method
				void swapBuffers();
				// GLFW window buffer swapping
				void pollEvents();
				// GLFW window time context
				double time();
				// Cleans up window
				void destroy();
			};
		}
	}
}