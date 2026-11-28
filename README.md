# Happy Wheels 360

A native Xbox 360 2D ragdoll-physics platformer prototype inspired by Happy Wheels. It is deliberately bloodless: impacts use cartoon effects and detachable ragdoll parts, with no blood textures, particles, or decals.

## Current prototype

- Verlet point-mass physics with fixed-step integration, gravity, damping, and distance constraints.
- Pogo rider with a compressible spring. The rider cannot walk: the left stick leans the body, and holding A compresses the spring; releasing A launches.
- LT releases a held object, or releases the pogo stick if no object is being held. RT grabs a nearby bottle or basketball.
- Right stick points both arms in 2D. Hands use damped, speed-limited motion to preserve ragdoll inertia.
- Blasts can detach arms or legs; hits to the head, neck, chest, or pelvis are fatal. No blood is rendered.
- Sample course includes a harpoon launcher, breakable bottle, bouncing/grabbable basketball, mannequin, checkpoint/finish trigger, and stylized proximity mines.
- Pause menu includes Resume, Controls, and Leave Level. Back restarts the level.

## Controls

- Left stick: lean the rider; it does not move the rider horizontally.
- Hold A: compress the pogo spring.
- Release A: launch/rebound.
- LT: release the held object; if not holding an object, release the pogo stick.
- RT: grab a nearby object.
- Right stick: point both arms; movement is damped and speed-limited.
- Start: pause; inspect controls or leave the level from the pause menu.
- Back: restart the current level.

## Build

Add all C++ source files under src to a native Xbox 360 XDK C++ application project. See BUILD.md for the source list and toolchain notes.

## Status

This source has not yet been compiled or run on an Xbox 360. Treat the first XDK build as an integration test; gameplay tuning will be needed after hardware testing.