#pragma once
#include <string>
#include <motor/PL3DGE.h>

// Contains central namespace for NeonVista
namespace NeonVista {
	namespace World {
		class Player {
		public:
			std::string name = "";
			bool initialize();
		};
		namespace Controls {
		}
	}
	class Core {
	public:
		bool initialize(PL3DGE::Motor* pl3dge);
	};
}