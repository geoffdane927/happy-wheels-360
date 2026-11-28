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

Use the C++ compiler, headers, libraries, and linker supplied by the same Xbox 360 XDK installation. The code expects Xbox 360 XTL / XInput definitions and Xbox 360 Direct3D 9 interfaces. Do not substitute desktop DirectX headers or desktop XInput libraries.

## Gameplay and controls

- Fixed 1/60-second Verlet simulation and procedural Direct3D renderer.
- Left stick leans the rider. There is no walking or horizontal drive input.
- Hold A to compress the pogo spring; release A to launch/rebound.
- LT releases a held object, or releases the pogo when no object is held. RT grabs a nearby bottle or basketball.
- Right stick points both arms with damped, speed-limited ragdoll motion.
- Start opens a pause menu with Resume, Controls, and Leave Level. Back restarts the current level.
- Harpoon and mine hazards apply physics impulses. Head/neck/chest/pelvis hits are fatal; limb hits can detach a limb.
- All effects are bloodless.

## Important status note

The source has not yet been compiled or run on an Xbox 360. Treat the first XDK build as an integration check.