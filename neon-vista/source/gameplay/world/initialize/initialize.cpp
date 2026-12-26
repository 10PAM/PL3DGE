#include <world/initialize/initialize.h>
#include <motor/PL3DGE.h>

using namespace PL3DGE;

// Initialization method
namespace NeonVista {
	namespace World
	{
		bool Player::initialize() {
			return true;
		}
		namespace Controls {

		}
	}

	// Initialiez gameplay scenes and logic
	bool Core::initialize(PL3DGE::Motor* pointer_PL3DGE) {
		this->PL3DGE = pointer_PL3DGE;
		run();
		return true;
	}

	// Run's scenes and gamplay
	void Core::run() {
		// Scene 1 gameplay test
		float* pointer_vertexPositions = NeonVista::World::SceneOne().vertexPositions;
		PL3DGE->renderer.drawMesh(&pointer_vertexPositions);
		PL3DGE->renderer.moveCamera(0.0f, 0.0f, 420.0f);
	}
}