#include <utilities/utilities.h>
#include <iostream>
#include <glad/glad.h>
#include <gl/GL.h>
#include <malloc.h>
#include <fstream>

namespace PL3DGE {
	namespace Utilities {
		// Outputs shader log
		namespace Logger {
			void printShaderLog(GLuint shader) {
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
			void printProgramLog(int program)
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
			bool checkOpenGLError()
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
			void outLog(const char* logText) {
				std::cout << logText << std::endl;
			}
		}

		namespace IO {
			namespace FileReader {
				std::string readShaderSource(const char* filePath) {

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
			}
		}
	}
}