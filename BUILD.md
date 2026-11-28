# Building the Xbox 360 prototype

This repository targets the native Xbox 360 XDK, not the desktop Windows DirectX SDK.

## Source files

Add these files to an Xbox 360 native C++ application project:

- src/main.cpp
- src/physics/Verlet.cpp
- src/input/Controls.cpp
- src/game/PogoRider.cpp
- src/game/SampleLevel.cpp
- src/render/Renderer.cpp

The matching headers are included from those source files.

## Toolchain

Use the C++ compiler, headers, libraries, and linker supplied by the same Xbox 360 XDK installation. The code expects the XDK definitions for Xbox 360 XTL / XInput (xtl.h, xinput.h) and Xbox 360 Direct3D 9 interfaces (d3d9.h).

Do not substitute desktop DirectX headers or desktop XInput libraries. Ensure the project is configured for the Xbox 360 target and that the XDK include/library directories are active.

## Gameplay and controls

- Fixed 1/60-second Verlet simulation and procedural Direct3D renderer.
- A compresses/releases the pogo spring; B releases the pogo stick.
- While detached, right stick aims the arms in two dimensions; X toggles grabbing/releasing nearby bottles and basketballs.
- Harpoon and mine hazards apply physics impulses. The ground mine is tuned as a nonfatal leg-detachment test; the elevated mine targets the torso and is fatal. Head/neck/chest/pelvis hits are fatal and display Rider Down.
- All effects are bloodless: no blood textures, particles, or decals are used.
- Sample course includes a basketball, bottle, second mannequin, harpoon, trigger/checkpoint, and mine.
- Start pauses, Xbox Back restarts, Y returns to the title menu.

## Important status note

The source has been committed, but it has **not yet been compiled or run on an Xbox 360**. The first build should be treated as an XDK integration check. Any SDK-specific API or project-setting differences discovered there should be corrected before treating the prototype as playable.
