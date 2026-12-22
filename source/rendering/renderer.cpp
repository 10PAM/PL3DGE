#include <rendering/renderer.h>
#include <glad/glad.h>
#include <string>

namespace PL3DGE {
	namespace Rendering {
		namespace ShaderManager {
			// Creates a shader program with vertex and fragment file path
			GLuint PL3DGE::Rendering::ShaderManager::createShaderProgram(const char* vertexPath, const char* fragmentPath) {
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



			// Method to Read Shader Source
			std::string PL3DGE::Rendering::ShaderManager::readShaderSource(const char* filePath) {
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