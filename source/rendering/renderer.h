#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <GLM/glm.hpp>
#define numVAOs 1
#define numVBOs 2

namespace PL3DGE {
	namespace Rendering {
		class Renderer {
			// Shader methods
		public:
			GLFWwindow* window;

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

			bool initialize(GLFWwindow* window);

			GLuint createShaderProgram(const char* vp, const char* fp);
			GLuint createShaderProgram(const char* vp, const char* gp, const char* fp);
			GLuint createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* fp);
			GLuint createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* gp, const char* fp);
			GLuint getRenderScene();

			void render(double currentTime);
			void moveCamera(int positionX, int positionY, int positionZ);
			void drawMesh(float* vertexPositions[]);
		};

		namespace OpenGL {
			// Checking for OpenGL Errorrs
			bool checkOpenGLError();
		}
	}
}