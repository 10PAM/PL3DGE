#pragma once
#include <string>
#include <PL3DGE/common/enums.h>

// Defines PL3DGE's core logic design
namespace PL3DGE {

	class Core {
	public:
		bool initialize(API api, WindowedMode windowMode, const std::string& title);
	};
}