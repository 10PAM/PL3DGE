#pragma once
#include <glad/glad.h>
#include <windowing/windowing.h>
#include <GLM/glm.hpp>
#define numVAOs 1
#define numVBOs 2

using namespace PL3DGE::Windowing;

namespace PL3DGE {
	namespace Rendering {
		class Renderer {
		public:
			// PL3DGE window reference
			PL3DGE::Windowing::GLFW::Window* window;
			// Camera attributes
			float cameraPositionX, cameraPositionY, cameraPositionZ;
			// Shader program
			GLuint renderingProgram;
			// Vertex Array Objects
			GLuint vao[numVAOs];
			// Vertex Buffer Objects
			GLuint vbo[numVBOs];
			// Model View Location, Projection Location
			GLuint mvLoc, pLoc;
			// Buffer Width, Buffer Height
			int width, height;
			// Aspect ratio
			float aspect;
			// GLM matrixes
			glm::mat4 pMat, viewMatrix, mMat, mvMat, transformMatrix, rotationMatrix;
			// Initialize renderer
			bool initialize(PL3DGE::Windowing::GLFW::Window* window);
			// Create shader program with vertex and fragmenet shaders
			GLuint createShaderProgram(const char* vp, const char* fp);
			GLuint createShaderProgram(const char* vp, const char* gp, const char* fp);
			GLuint createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* fp);
			GLuint createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* gp, const char* fp);
			GLuint getRenderingProgram();
			// Render method
			void render(double currentTime);
			// Reposition camera
			void moveCamera(int positionX, int positionY, int positionZ);
			// Draw a mesh from vertices
			void drawMesh(float* vertexPositions[]);
		};

		namespace OpenGL {
			// Checking for OpenGL Errorrs
			bool checkOpenGLError();
		}
	}
}