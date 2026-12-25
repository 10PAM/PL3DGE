#pragma once
#include <utilities/enums.h>
#include <GLFW/glfw3.h>
namespace PL3DGE {
	namespace Windowing {
		namespace GLFW {
			class Window {
			public:
				// PL3DGE window default constructor
				Window();
				// PL3DGE window default destructor
				~Window();
				// PL3DGE window reference 
				GLFWwindow* window;
				// Initialize GLFW window
				bool initialize(API renderAPI, WindowedMode WindowMode, int WindowResolutionX, int WindowResolutionY, const char* windowTitle);
				// Set GLFW window's icon
				void setWindowIcon(GLFWwindow* window, const char* iconPath);
				// GLFW window reference
				GLFWwindow* getWindow();
			};
		}
	}
}