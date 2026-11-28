# Happy Wheels 360

A native Xbox 360 ragdoll-physics platformer prototype inspired by Happy Wheels, with deliberately bloodless cartoon effects.

## Current prototype

- Fixed-step Verlet physics and procedural Direct3D renderer.
- Pogo rider with compressible spring, no walking, left-stick lean, and A-to-compress/release-to-launch controls.
- RT grabs nearby props. In ragdoll mode, RT can also latch a nearby hand to the floor or either side wall; LT releases the hand.
- Right-stick radial distance controls arm reach: centered is tucked in, pushed outward is extended. Arms use two-bone IK-style elbows with damped, speed-limited hand movement.
- While mounted on the pogo, arm extension and direction apply a small upper-body counter-pull to help lean toward/away from the pogo.
- Detachable limbs, fatal torso/head impacts, stylized mines, bottle, basketball, harpoon, checkpoint and finish.
- Start pauses; pause menu includes Resume, Controls, Leave Level. Back restarts the level.

## Controls

- Left stick: lean while on the pogo.
- Hold A: compress spring; release A: launch.
- LT: release a grabbed object, surface grip, or pogo (in that priority order).
- RT: grab a prop, or grab floor/wall with a hand in ragdoll mode.
- Right stick: direction aims arms; distance from center controls how far they extend.
- Start: pause. Back: restart.

## Build and status

Add all C++ source files under src to a native Xbox 360 XDK C++ application project. See BUILD.md. The code has not yet been compiled or run on Xbox 360; the first XDK build remains an integration test.