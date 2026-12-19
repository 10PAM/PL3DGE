#pragma once
#include <string>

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
		bool initialize();
	};
}