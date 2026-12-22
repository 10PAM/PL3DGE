#pragma once
#include <glad/glad.h>
#include <string>
#include <GLFW/glfw3.h>
#ifdef _WIN32
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")
#endif

namespace PL3DGE {
	namespace Utilities {
		namespace Windowing {
			class Window {
			public:
				// Initialize GLFW window
				bool initialize(GLFWwindow* window);
				void display(GLFWwindow* window, double currentTime);
				void setWindowIcon(GLFWwindow* window, const char* iconPath);
			};
		}

		namespace OpenGL {
			// Checking for OpenGL Errorrs
			bool checkOpenGLError();
		}

		namespace Logger {
			// Outputting logs
			void printShaderLog(GLuint shader);
			void outLog(const char* logText);
			void printProgramLog(int prog);
		}
	}
}