#pragma once
#include <glad/glad.h>
#include <string>

namespace PL3DGE {
	namespace Utilities {
		namespace IO {
			namespace FileReader {
				// Method to Read Shader Source
				std::string readShaderSource(const char* filePath);
			}
		}
		namespace Logger {
			// Outputting logs
			void printShaderLog(GLuint shader);
			void outLog(const char* logText);
			void outLog(float logText);
			void printProgramLog(int prog);
		}
	}
}