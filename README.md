# Happy Wheels 360

A native Xbox 360 ragdoll-physics platformer prototype inspired by Happy Wheels, with deliberately bloodless cartoon effects.

## Current prototype

- Fixed-step Verlet physics and procedural Direct3D renderer.
- Pogo rider with compressible spring, no walking, left-stick lean, and A-to-compress/release-to-launch controls.
- RT grabs nearby props. In ragdoll mode, RT can also latch a nearby hand to the floor or either side wall; LT releases that hand.
- Right-stick direction aims both arms. Distance from stick center controls arm reach: center tucks the hands inward, edge extends them. Arms use two-bone IK-style elbow positioning with damped, speed-limited hand motion.
- In pogo mode, arm extension and direction create a small upper-body counter-pull, allowing the rider to lean toward or away from the pogo.
- Spring-loaded spike pads, boosters, and jump pads: their top plates snap upward when the rider or a loose prop is on them, launching it with different strengths. Spike-pad tips are harmless cartoon styling.
- Detachable limbs, fatal torso/head impacts, stylized mines, bottle, basketball, harpoon, checkpoint and finish.
- Start pauses; pause menu includes Resume, Controls, Leave Level. Back restarts the level.

## Controls

- Left stick: lean while on the pogo.
- Hold A: compress spring; release A: launch.
- LT: release a held object, a surface grip, or the pogo (in that order).
- RT: grab a nearby prop, or grab the floor/wall with a hand in ragdoll mode.
- Right stick: direction aims arms; distance from center controls extension.
- Start: pause. Back: restart.

## Build and status

Open `HappyWheels360.sln` in Visual Studio 2010 with the Xbox 360 XDK platform integration installed. See BUILD.md for prerequisites and build notes. The code has not yet been compiled or run on Xbox 360; the first XDK build remains an integration test.