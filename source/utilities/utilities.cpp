#include <utilities/utilities.h>
#include <glad/glad.h>
#include <iostream>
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

			// General logging
			void outLog(const char* logText) {
				std::cout << logText << std::endl;
			}

			// Single float logging
			void outLog(float logText) {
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