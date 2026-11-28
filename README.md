# Happy Wheels 360

A native Xbox 360 2D physics-platformer prototype inspired by Happy Wheels. The presentation is deliberately bloodless: impacts use cartoon effects, detachable ragdoll parts, and no blood textures or particles.

## Current prototype

- Verlet point-mass physics with fixed-step integration, gravity, damping, and distance constraints.
- Pogo-stick rider with spring compression/rebound and a B-button pogo release.
- Detached-pogo mode: right stick aims both arms in two dimensions; X grabs or releases nearby bottles and basketballs.
- Ragdoll damage: blasts can detach arms or legs; hits to the head, neck, chest, or pelvis are fatal. Fatal hits show a simple Rider Down overlay. No blood is rendered.
- Sample course includes a harpoon launcher, breakable bottle, bouncing/grabbable basketball, mannequin character, checkpoint/finish trigger, and two proximity mines: a ground mine designed to detach legs without killing the rider, and an elevated mine designed for fatal torso hits; explosions are stylized expanding rings.
- Title menu, controls page, pause menu, restart, and return-to-menu flow.

## Controls

- Left stick / D-pad left-right: move.
- Right stick: lean while holding the pogo; aim both arms when the pogo is dropped.
- A: compress/release pogo spring.
- B: let go of the pogo.
- X: grab/release a nearby bottle or basketball while the pogo is dropped.
- Start: pause / resume.
- Xbox Back: restart.
- Y: return to title menu.
- D-pad up/down and A: menu navigation.

## Build

Add all C++ source files under src to a native Xbox 360 XDK C++ application project. See BUILD.md for the source list and toolchain notes.

## Status

This is an early gameplay scaffold. The source has **not yet been compiled or run on an Xbox 360**; treat the first XDK build as an integration test. The mine and damage rules are simple gameplay prototypes and need tuning after hardware testing.
