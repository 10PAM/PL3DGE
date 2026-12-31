#include <glad/glad.h>
#include <rendering/renderer.h>
#include <utilities/utilities.h>
#include <windowing/windowing.h>
#include <GLFW/glfw3.h>
#include <GLM/glm.hpp>
#include <GLM/fwd.hpp>
#include <GLM/detail/qualifier.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <cmath>
#include <stack>

using namespace PL3DGE::Utilities;
using namespace PL3DGE::Windowing;

namespace PL3DGE {
	namespace Rendering {
		// Initializes PL3DGE
		bool Renderer::initialize(PL3DGE::Windowing::GLFW::Window* window) {
			// Save PL3DGE window reference
			this->window = window;
			// Test GLAD
			if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
				PL3DGE::Utilities::Logger::outLog("GLAD initialization failed!");
				return false;
			}
			// Default shaders (fallbacK)
			const char* fallbackVertexShader = "source/rendering/shaders/vertexShader.glsl";
			const char* fallbackFragmentShader = "source/rendering/shaders/fragmentShader.glsl";
			renderingProgram = createShaderProgram(fallbackVertexShader, fallbackFragmentShader);
			// Default window clear color
			glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
			glEnable(GL_DEPTH_TEST);
			glDepthFunc(GL_LEQUAL);
			// Default camera position
			moveCamera(0.0f, 0.0f, 8.0f);
			// Build Perspective Matrix
			window->getFrameBufferSize(&window->width, &window->height);
			window->aspect = (float)window->width / (float)window->height;
			window->pMat = glm::perspective(1.0472f, window->aspect, 0.1f, 1000.0f); // 1.0472 radians = 60 degrees
			// glfwSwapInterval => vsync: 0 = off; 1 = on;
			glfwSwapInterval(1);
			return true;
		}

		// Draws a mesh using provided vertex positioning data
		void Renderer::drawMesh(float* vertexPositions[]) {

			// Cube
			float cubePositions[108] = {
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

			// Pyramid
			float pyramidPositions[54] = {
				-1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, 0.0f, 1.0f, 0.0f, // front face
				1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 0.0f, 1.0f, 0.0f, // right face
				1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 0.0f, 1.0f, 0.0f, // back face
				-1.0f, -1.0f, -1.0f, -1.0f, -1.0f, 1.0f, 0.0f, 1.0f, 0.0f, // left face
				-1.0f, -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, // base - left front
				1.0f, -1.0f, 1.0f, -1.0f, -1.0f, -1.0f, 1.0f, -1.0f, -1.0f // base - right back
			};

			glGenVertexArrays(1, vao); // at least 1 VAO
			glBindVertexArray(vao[0]);
			glGenBuffers(numVBOs, vbo); // at least 2 VBOs

			// create cube
			glBindBuffer(GL_ARRAY_BUFFER, vbo[0]);
			glBufferData(GL_ARRAY_BUFFER, sizeof(cubePositions), cubePositions, GL_STATIC_DRAW);

			// create pyramid
			glBindBuffer(GL_ARRAY_BUFFER, vbo[1]);
			glBufferData(GL_ARRAY_BUFFER, sizeof(pyramidPositions), pyramidPositions, GL_STATIC_DRAW);
		}

		// Move's the rendering camera to specified position
		void Renderer::moveCamera(int positionX, int positionY, int positionZ) {
			this->cameraPositionX = positionX;
			this->cameraPositionY = positionY;
			this->cameraPositionZ = positionZ;
		}

		// Returns shader program
		GLuint Renderer::getRenderingProgram() {
			return this->renderingProgram;
		}

		// Render's a scene
		void Renderer::render(double currentTime) {
			// Clear Buffer Bits
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

			// Use GL Program
			glUseProgram(renderingProgram);

			// Get Uniform Variables for MV and Projection Matrices
			mvLoc = glGetUniformLocation(renderingProgram, "v_matrix");
			pLoc = glGetUniformLocation(renderingProgram, "p_matrix");

			// build view Matrix, Model Matrix, and Model-View Matrix
			viewMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(-cameraPositionX, -cameraPositionY, -cameraPositionZ));
			modelViewStack.push(viewMatrix);

			// pyramid (buffer 1)
			modelViewStack.push(modelViewStack.top());
			modelViewStack.top() *= glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f)); // sun position
			modelViewStack.push(modelViewStack.top());
			modelViewStack.top() *= glm::rotate(glm::mat4(1.0f), (float)currentTime, glm::vec3(1.0f, 0.0f, 0.0f));

			glUniformMatrix4fv(mvLoc, 1, GL_FALSE, glm::value_ptr(modelViewStack.top()));
			glUniformMatrix4fv(pLoc, 1, GL_FALSE, glm::value_ptr(window->pMat));

			glBindBuffer(GL_ARRAY_BUFFER, vbo[1]);
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
			glEnableVertexAttribArray(0);

			glEnable(GL_DEPTH_TEST);
			glDepthFunc(GL_LEQUAL);
			glDrawArrays(GL_TRIANGLES, 0, 18);
			modelViewStack.pop();

			// cube (buffer 0)
			modelViewStack.push(modelViewStack.top());
			modelViewStack.top() *= glm::translate(glm::mat4(1.0f), glm::vec3(sin((float)currentTime * 4.0), 0.0f, cos((float)currentTime) * 4.0)); // sun position
			modelViewStack.push(modelViewStack.top());
			modelViewStack.top() *= glm::rotate(glm::mat4(1.0f), (float)currentTime, glm::vec3(0.0f, 1.0f, 0.0f)); // planet rotate

			glUniformMatrix4fv(mvLoc, 1, GL_FALSE, glm::value_ptr(modelViewStack.top()));
			glUniformMatrix4fv(pLoc, 1, GL_FALSE, glm::value_ptr(window->pMat));

			glBindBuffer(GL_ARRAY_BUFFER, vbo[0]);
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
			glEnableVertexAttribArray(0);

			glEnable(GL_DEPTH_TEST);
			glDepthFunc(GL_LEQUAL);
			glDrawArrays(GL_TRIANGLES, 0, 36);
			modelViewStack.pop();

			// cube moon (buffer 0)
			modelViewStack.push(modelViewStack.top());
			modelViewStack.top() *= glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, sin((float)currentTime)*2.0, cos((float)currentTime) * 2.0));
			modelViewStack.push(modelViewStack.top());
			modelViewStack.top() *= glm::rotate(glm::mat4(1.0f), (float)currentTime, glm::vec3(0.0f, 0.0f, 1.0f)); // moon rotate
			modelViewStack.top() *= glm::scale(glm::mat4(1.0f), glm::vec3(0.25f, 0.25f, 0.25f)); // scale down

			glUniformMatrix4fv(mvLoc, 1, GL_FALSE, glm::value_ptr(modelViewStack.top()));
			glUniformMatrix4fv(pLoc, 1, GL_FALSE, glm::value_ptr(window->pMat));

			glBindBuffer(GL_ARRAY_BUFFER, vbo[0]);
			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
			glEnableVertexAttribArray(0);

			glEnable(GL_DEPTH_TEST);
			glDepthFunc(GL_LEQUAL);
			glDrawArrays(GL_TRIANGLES, 0, 36);

			// removes moon scale/rotation/position, planet position, sun position, and view matrices from stack
			modelViewStack.pop();
			modelViewStack.pop();
			modelViewStack.pop();
			modelViewStack.pop();
		}

		// Creates a shader program using vertex path and fragment path
		GLuint Renderer::createShaderProgram(const char* vertexPath, const char* fragmentPath) {
			GLuint vShader = glCreateShader(GL_VERTEX_SHADER);
			GLuint fShader = glCreateShader(GL_FRAGMENT_SHADER);

			std::string vertShaderStr = PL3DGE::Utilities::IO::FileReader::readShaderSource(vertexPath);
			std::string fragShaderStr = PL3DGE::Utilities::IO::FileReader::readShaderSource(fragmentPath);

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

		// Create shader program with vertex, g?, and fragment shader files
		GLuint Renderer::createShaderProgram(const char* vertexPath, const char* gp, const char* fragmentPath)
		{
			return GLuint();
		}

		// Create shader program with vertex, tCS?, tES?, and fragment shader files
		GLuint Renderer::createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* fp)
		{
			return GLuint();
		}

		// Creates shader program with vertex, tCS, tES, gp, and fragment shader files
		GLuint Renderer::createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* gp, const char* fp)
		{
			return GLuint();
		}

		namespace OpenGL {
			// Checks for OpenGL errors and returns true if an error is found
			bool checkOpenGLError()
			{
				bool foundError = false;
				int glErr = glGetError();
				while (glErr != GL_NO_ERROR) {
					PL3DGE::Utilities::Logger::outLog("glError: " + glErr);
					foundError = true;
					glErr = glGetError();
				}
				return foundError;
			}
		}
	}

}