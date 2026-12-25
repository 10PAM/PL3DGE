#include <rendering/renderer.h>
#include <utilities/utilities.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <GLM/glm.hpp>
#include <GLM/fwd.hpp>
#include <GLM/detail/qualifier.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include <cmath>

using namespace PL3DGE::Utilities;

namespace PL3DGE {
	namespace Rendering {

		ShaderManager* ShaderManager::initialize(const char* vertexShaderPath, const char* fragmentShaderPath) {
			renderingProgram = createShaderProgram(vertexShaderPath, fragmentShaderPath);
			cameraX = 0.0f; cameraY = 0.0f; cameraZ = 420.0f;
			cubeLocX = 0.0f; cubeLocX = -2.0f; cubeLocZ = 0.0f;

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

			return this;
		}

		ShaderManager::ShaderManager() {

		}

		ShaderManager::~ShaderManager() {

		}

		// Initializes GLFW window
		GLuint ShaderManager::getRenderScene() {
			return this->renderingProgram;
		}

		void ShaderManager::render(GLFWwindow* window, double currentTime) {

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

		//namespace ShaderManager {
			// Creates a shader program with vertex and fragment file path
		GLuint ShaderManager::createShaderProgram(const char* vertexPath, const char* fragmentPath) {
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
		GLuint ShaderManager::createShaderProgram(const char* vertexPath, const char* gp, const char* fragmentPath)
		{
			return GLuint();
		}

		// Create shader program with vertex, tCS?, tES?, and fragment shader files
		GLuint ShaderManager::createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* fp)
		{
			return GLuint();
		}

		// Creates shader program with vertex, tCS, tES, gp, and fragment shader files
		GLuint ShaderManager::createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* gp, const char* fp)
		{
			return GLuint();
		}

		namespace OpenGL {
			// Checks for OpenGL errors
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

