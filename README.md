# Piceno's Lightweight 3D Game Engine (PL3DGE)
<img width="250" height="250" alt="PL3DGE_Icon" src="https://github.com/user-attachments/assets/116f1044-0e2b-477f-b2c8-37198c2bea82" />

# About
PL3DGE is a general multipurpose 3D game engine made to be "lightweight" like its name implies. This means that PL3DGE will handle all 3D graphics rendering, so long as you can handle all the debugging and 3D implementation needs for your project(s). Governed under an open-source license, you can modify, share, and redistribute as needed.

# Features  
- Programmed in C++
- Windowing API: GLFW
- Graphics API(s): OpenGL, Vulkan 
- Audio API: OpenAL (Open Audio Library)
- Physics: In-house custom physics
- Rendering: In-house custom rendering

# AI Policy  
As AI continues to expand exponentially, PL3DGE's pledge is to refrain from source development using AI as much as possible, and strives for key development refraining from complete AI use and/or AI integration via agentic coding. Despite setbacks that may arise from this, Piceno strives to be a company that takes into consideration the true need for human software engineers when it comes to developing critical and meaningful software.

# How To
## Running a Custom Game (game.cpp as entry point) via PL3DGE
```cpp
// File: game.cpp
#include <motor/PL3DGE.h>
#include <utilities/enums.h>
#include <initialize/initialize.h> // game initialization source

// Entry point of PL3DGE and Custom Game's Linked Executable
int main() {
	// Initialize PL3DGE
	PL3DGE::Motor pl3dge = PL3DGE::Motor();
	if (!pl3dge.initialize(API::OPENGL, WindowedMode::WINDOWED, 1920, 1080, "Game Name")) {
		return -1;
	}
  
	// Initialize custom game's gameplay
	if (!Game::Core().initialize(&pl3dge)) {
		return -1;
	}

	// Define any PL3DGE properties
	pl3dge.window.setWindowIcon("source/media/images/icons/game/game_icon.png");

	// Start game via PL3DGE
	pl3dge.run();
}
```
