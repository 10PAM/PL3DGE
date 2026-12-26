# PL3DGE (Piceno's Lightweight 3D Game Engine)
<img width="250" height="250" alt="PL3DGE_Icon" src="https://github.com/user-attachments/assets/116f1044-0e2b-477f-b2c8-37198c2bea82" />

# About
PL3DGE is a general multipurpose 3D game engine made to be "lightweight" like its name implies. This means that PL3DGE will handle all 3D graphics rendering, so long as you can handle all the debugging and 3D implementation needs for your project(s). Governed under an open-source license, you can modify, share, and redistribute as needed.

# Features  
- Programmed in C++  
- Graphics API: OpenGL  
- Audio API: OpenAL (Open Audio Library)

# Running a Custom Game (game.cpp as entry point) via PL3DGE (Example)

```cpp
// File: game.cpp
#include <motor/PL3DGE.h>
#include <utilities/enums.h>
#include <initialize/initialize.h> // game initialization source

// Entry point of PL3DGE and Custom Game's Linked Executable
int main() {
	// Initialize PL3DGE
	PL3DGE::Motor pl3dge = PL3DGE::Motor();
	if (!pl3dge.initialize(API::OPENGL, WindowedMode::WINDOWED, 1920, 1080, "Neon Vista")) {
		return -1;
	}
  
	// Initialize custom game's gameplay
	if (!Game::Core().initialize(&pl3dge)) {
		return -1;
	}

	// Define any PL3DGE properties
	pl3dge.window.setWindowIcon("source/media/images/icons/pl3dge/PL3DGE_icon.png");

	// Start game via PL3DGE
	pl3dge.run();
}
```
