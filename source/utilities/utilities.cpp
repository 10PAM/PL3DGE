#include <utilities/utilities.h>
#include <iostream>
#include <string>
#include <fstream>
#include <GLM/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// STB Image
#define STB_IMAGE_IMPLEMENTATION
#include <stb/stb_image.h>

#define numVAOs 1
#define numVBOs 2

namespace PL3DGE {
	namespace Utilities {
		// Window Icon setup via GLFW and stb_image.h
		void PL3DGE::Utilities::setWindowIcon(GLFWwindow* window, const char* iconPath) {
			GLFWimage images[1];

			// Force 4 channels (RGBA) as required by GLFW
			images[0].pixels = stbi_load(iconPath, &images[0].width, &images[0].height, 0, 4);

			if (images[0].pixels) {
				glfwSetWindowIcon(window, 1, images);
				stbi_image_free(images[0].pixels);
			}
		}

		// Camera Properties
		float cameraX, cameraY, cameraZ;
		float cubeLocX, cubeLocY, cubeLocZ;

		// Rendering variables
		GLuint renderingProgram;
		GLuint vao[numVAOs];
		GLuint vbo[numVBOs];

		// Allocate variables used in display() function
		GLuint vLoc, pLoc;
		int width, height;
		float aspect;
		glm::mat4 pMat, vMat, mMat, mvMat, transformMatrix, rotationMatrix;

		// Sets up rendering item vertices
		static void setupVertices(void) {

			// Cube
			float vertexPositions[108] = {
				-1.0f, 1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f,
				1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 1.0f, -1.0f,
				1.0f, -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f, -1.0f,
				1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f,
				1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
				-1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
				-1.0f, -1.0f, 1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, 1.0f,
				-1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, 1.0f,
				-1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f,
				1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f,
				-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 1.0f,
				1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f
			};

			// Generate + Bind: Arrays and Buffers

			glGenVertexArrays(1, vao);
			glBindVertexArray(vao[0]);
			glGenBuffers(numVBOs, vbo);

			glBindBuffer(GL_ARRAY_BUFFER, vbo[0]);
			glBufferData(GL_ARRAY_BUFFER, sizeof(vertexPositions), vertexPositions, GL_STATIC_DRAW);

		}

		// Method to Read Shader Source
		std::string PL3DGE::Utilities::readShaderSource(const char* filePath) {
			std::string content;
			std::ifstream fileStream(filePath, std::ios::in);
			std::string line = "";

			if (!fileStream || !fileStream.is_open()) {
				return "";
			}

			while (!fileStream.eof()) {
				std::getline(fileStream, line);
				content.append(line + "\n");
			}

			fileStream.close();
			return content;
		}

		// Creates a shader program with vertex and fragment file path
		GLuint PL3DGE::Utilities::createShaderProgram(const char* vertexPath, const char* fragmentPath) {
			GLuint vShader = glCreateShader(GL_VERTEX_SHADER);
			GLuint fShader = glCreateShader(GL_FRAGMENT_SHADER);

			std::string vertShaderStr = readShaderSource(vertexPath);
			std::string fragShaderStr = readShaderSource(fragmentPath);

			const char* vertShaderSrc = vertShaderStr.c_str();
			const char* fragShaderSrc = fragShaderStr.c_str();

			glShaderSource(vShader, 1, &vertShaderSrc, NULL);
			glShaderSource(fShader, 1, &fragShaderSrc, NULL);

			glCompileShader(vShader);
			glCompileShader(fShader);

			GLuint vfProgram = glCreateProgram();
			glAttachShader(vfProgram, vShader);
			glAttachShader(vfProgram, fShader);
			glLinkProgram(vfProgram);

			return vfProgram;
		}

		// Initializes GLFW window
		bool PL3DGE::Utilities::initializeWindow(GLFWwindow* window) {
			renderingProgram = createShaderProgram("source/rendering/shaders/vertShader.glsl", "source/rendering/shaders/fragShader.glsl");
			cameraX = 0.0f; cameraY = 0.0f; cameraZ = 420.0f;
			cubeLocX = 0.0f; cubeLocX = -2.0f; cubeLocZ = 0.0f;
			setupVertices();
			return true;
		}


		// Display GLFW Window
		void PL3DGE::Utilities::display(GLFWwindow* window, double currentTime) {

			// Clear Buffer Bits
			glClear(GL_DEPTH_BUFFER_BIT);
			glClear(GL_COLOR_BUFFER_BIT);

			// Use GL Program
			glUseProgram(renderingProgram);

			// Get Uniform Variables for MV and Projection Matrices
			vLoc = glGetUniformLocation(renderingProgram, "v_matrix");
			pLoc = glGetUniformLocation(renderingProgram, "p_matrix");

			// Build Perspective Matrix
			glfwGetFramebufferSize(window, &width, &height);
			aspect = (float)width / (float)height;
			pMat = glm::perspective(1.0472f, aspect, 0.1f, 1000.0f); // 1.0472 radians = 60 degrees

			// build view Matrix, Model Matrix, and Model-View Matrix
			vMat = glm::translate(glm::mat4(1.0f), glm::vec3(-cameraX, -cameraY, -cameraZ));

			for (int i = 0; i < 24; ++i) {

				// Time Factor
				float timeFactor = (float)currentTime + i;

				// Use Current Time to Computer Different Translation in x, y, and z
				transformMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(sin(0.35f * timeFactor) * 8.0f, cos(0.52f * timeFactor) * 8.0f, sin(0.7f * timeFactor) * 8.0f));
				rotationMatrix = glm::rotate(glm::mat4(1.0f), 1.75f * timeFactor, glm::vec3(0.0f, 1.0f, 0.0f));
				rotationMatrix = glm::rotate(rotationMatrix, 1.75f * timeFactor, glm::vec3(1.0f, 0.0f, 0.0f));
				rotationMatrix = glm::rotate(rotationMatrix, 1.75f * timeFactor, glm::vec3(0.0f, 0.0f, 1.0f));
				mMat = transformMatrix * rotationMatrix;
				mvMat = vMat * mMat;

				// Copy Perspective and MV matrices to coressponding uniform Variables
				glUniformMatrix4fv(vLoc, 1, GL_FALSE, glm::value_ptr(vMat));
				timeFactor = ((float)currentTime);
				glUniform1f(glGetUniformLocation(renderingProgram, "tf"), (float)timeFactor);
				glUniformMatrix4fv(pLoc, 1, GL_FALSE, glm::value_ptr(pMat));

				// Associate VBO with the Corresponding Vertex Attribute in the Vertex Shader
				glBindBuffer(GL_ARRAY_BUFFER, vbo[0]);
				glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
				glEnableVertexAttribArray(0);

				// Adjust OpenGL settings and draw model
				glDrawArraysInstanced(GL_TRIANGLES, 0, 36, 100000);
				glEnable(GL_DEPTH_TEST);
				glDepthFunc(GL_LEQUAL);
				glDrawArrays(GL_TRIANGLES, 0, 36);

			}
		}

		// Outputs shader log
		void PL3DGE::Utilities::printShaderLog(GLuint shader) {
			int len = 0;
			int chWrittn = 0;
			char* log;
			glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
			if (len > 0) {
				log = (char*)malloc(len);
				glGetShaderInfoLog(shader, len, &chWrittn, log);
				std::cout << "Shader Info Log: " << log << std::endl;
				free(log);
			}
		}

		// Output program log
		void PL3DGE::Utilities::printProgramLog(int program)
		{
			int len = 0;
			int chWrittn = 0;
			char* log;
			glGetProgramiv(program, GL_INFO_LOG_LENGTH, &len);
			if (len > 0) {
				log = (char*)malloc(len);
				glGetProgramInfoLog(program, len, &chWrittn, log);
				std::cout << "Program Info Log: " << log << std::endl;
				free(log);
			}
		}

		// Checks for OpenGL errors
		bool PL3DGE::Utilities::checkOpenGLError()
		{
			bool foundError = false;
			int glErr = glGetError();
			while (glErr != GL_NO_ERROR) {
				std::cout << "glError: " << glErr << std::endl;
				foundError = true;
				glErr = glGetError();
			}
			return foundError;
		}

		// General logging
		void PL3DGE::Utilities::outLog(const char* logText) {
			std::cout << logText << std::endl;
		}

		// Create shader program with vertex, g?, and fragment shader files
		GLuint PL3DGE::Utilities::createShaderProgram(const char* vertexPath, const char* gp, const char* fragmentPath)
		{
			return GLuint();
		}

		// Create shader program with vertex, tCS?, tES?, and fragment shader files
		GLuint PL3DGE::Utilities::createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* fp)
		{
			return GLuint();
		}

		// Creates shader program with vertex, tCS, tES, gp, and fragment shader files
		GLuint PL3DGE::Utilities::createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* gp, const char* fp)
		{
			return GLuint();
		}
	}
}