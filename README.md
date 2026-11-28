# Happy Wheels 360

A native Xbox 360 2D physics-platformer prototype inspired by Happy Wheels, with cartoon-style impacts and no graphic injury effects.

## Current prototype

- Verlet point-mass physics with fixed-step integration, gravity, damping, and distance constraints.
- Procedural Direct3D primitive renderer plus a compact 5x5 bitmap font.
- Pogo-stick rider with spring compression, rebound, movement, and leaning.
- Title menu, controls screen, pause menu, restart, and return-to-menu flow.
- Sample course containing a wall-mounted harpoon launcher with moving projectile and soft knockback, a breakable bottle, a bouncing basketball, a second mannequin-style character, a trigger/checkpoint and finish zone, platforms, and a ramp.

## Controls

- Left stick / D-pad left-right: move.
- Right stick: lean.
- A: compress/release the pogo spring.
- Start: pause / resume.
- Xbox Back: restart the course.
- B: return to the title menu (or leave the controls page).

Menu navigation uses D-pad up/down and A to select.

## Build

Add all C++ source files under src to a native Xbox 360 XDK C++ application project. See BUILD.md for the source list and toolchain notes.

## Status

This is still an early gameplay scaffold. The source has **not yet been compiled or run on an Xbox 360**; treat the first XDK build as an integration test. Object interactions and the sample course are deliberately lightweight and will need further tuning after hardware testing.
