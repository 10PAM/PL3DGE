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

class Utils {
public:
	Utils() {};
	~Utils() {};

	// Shader methods
	static GLuint createShaderProgram(const char* vp, const char* fp);
	static GLuint createShaderProgram(const char* vp, const char* gp, const char* fp);
	static GLuint createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* fp);
	static GLuint createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* gp, const char* fp);
	static std::string readShaderSource(const char* filePath);

	// Initialization methods
	static bool init(GLFWwindow* window);
	static void display(GLFWwindow* window, double currentTime);
	static void setWindowIcon(GLFWwindow* window, const char* iconPath);

	// Method to Output Shader Log
	static void printShaderLog(GLuint shader);

	static void outLog(const char* logText);

	// Method to Output Program Log
	static void printProgramLog(int prog);

	// Method to Output OpenGL Errorrs
	bool checkOpenGLError();
};
