#pragma once
namespace PL3DGE {
	namespace Rendering {
		namespace ShaderManager {
			// Shader methods
			GLuint createShaderProgram(const char* vp, const char* fp);
			GLuint createShaderProgram(const char* vp, const char* gp, const char* fp);
			GLuint createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* fp);
			GLuint createShaderProgram(const char* vp, const char* tCS, const char* tES, const char* gp, const char* fp);
			std::string readShaderSource(const char* filePath);
		}
	}
}