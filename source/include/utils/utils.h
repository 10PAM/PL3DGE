#pragma once
#include <glad/glad.h>
#include <string>
#include <GLFW/glfw3.h>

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

	// Method to Output Shader Log
	static void printShaderLog(GLuint shader);

	static void outLog(const char* logText);

	// Method to Output Program Log
	static void printProgramLog(int prog);

	// Method to Output OpenGL Errorrs
	bool checkOpenGLError();
};
