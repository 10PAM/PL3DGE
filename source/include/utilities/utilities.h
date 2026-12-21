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
		// Shader methods
		GLuint createShaderProgram(const char* vp, const char* fp);
		GLuint createShaderProgram(const char* vp, const char* gp, const char* fp);
		GLuint createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* fp);
		GLuint createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* gp, const char* fp);
		std::string readShaderSource(const char* filePath);

		// Initialization methods
		bool init(GLFWwindow* window);
		void display(GLFWwindow* window, double currentTime);
		void setWindowIcon(GLFWwindow* window, const char* iconPath);

		// Method to Output Shader Log
		void printShaderLog(GLuint shader);

		void outLog(const char* logText);

		// Method to Output Program Log
		void printProgramLog(int prog);

		// Method to Output OpenGL Errorrs
		bool checkOpenGLError();
	}
}