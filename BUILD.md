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

## Current prototype behavior

- Fixed 1/60-second physics updates with a capped catch-up loop.
- Verlet integration with damping, gravity, iterative distance constraints, and simple floor/side-wall collision.
- Articulated pogo rider with spring compression and rebound.
- Title menu, controls page, pause menu, restart, and return-to-menu.
- Procedural rendering and a small bitmap font; no external assets are required.
- Harpoon projectile with soft knockback, breakable bottle interaction, bouncing basketball, mannequin character, and trigger/checkpoint/finish zone.

## Controls

- Left stick / D-pad left-right: move.
- Right stick: lean.
- A: compress/release pogo spring; confirm menu selection.
- Start: pause / resume.
- Xbox Back: restart the course.
- B: return to title menu.
- Menu navigation: D-pad up/down.

## Important status note

The source has been committed, but it has **not yet been compiled or run on an Xbox 360**. The first build should be treated as an XDK integration check. Any SDK-specific API or project-setting differences discovered there should be corrected before treating the prototype as playable.
