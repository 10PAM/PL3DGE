#include <PL3DGE/PL3DGE.h>
#include <PL3DGE/common/enums.h>
#include <string>

// Initializes PL3DGE
namespace PL3DGE {

	API graphicsAPI = API::UNDEFINED;
	std::string windowTitle;
	int windowTargetWidth = 0;
	int windowTargetHeight = 0;

	namespace Core {
		// Returns true if initialized; false otherwise
		bool initialize(API api, WindowedMode windowMode, const std::string& title) {
			graphicsAPI = api;
			windowTitle = title;

            /*Config::Init();
            if (!GLFW::Init(api, windowMode)) {
                return false;
            }

            if (GetAPI() == API::OPENGL) {
                OpenGL::BackEnd::Init();
            }
            else if (GetAPI() == API::VULKAN) {
                if (!Vulkan::BackEnd::Init()) {
                    return false;
                }
            }

            ResourceManager::Init();
            Time::Init();
            Audio::Init();
            Synth::Init();
            Input::Init(GetWindowPointer());
            InputMulti::Init();

            AssetCompiler::CompileOutOfDateAssets();
            AssetLoader::Init(maxCompressedTextureResolution);

            glfwShowWindow(static_cast<GLFWwindow*>(GetWindowPointer()));*/

			return true;
		}
	}
}
