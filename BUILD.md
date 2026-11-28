# Building the Xbox 360 prototype

This repository targets the native Xbox 360 XDK.

## Source files

Add all C++ files under src to an Xbox 360 native C++ application project. Use the headers and libraries from the same XDK installation, including XTL, XInput, and Xbox 360 Direct3D 9. Do not substitute desktop DirectX/XInput libraries.

## Gameplay and controls

- Fixed-step Verlet physics and procedural Direct3D rendering.
- Left stick leans the rider; no walking movement.
- Hold A to compress the pogo spring; release A to launch.
- LT releases a held prop, a ragdoll hand surface grip, or the pogo (in that priority order).
- RT grabs nearby props. With the pogo detached, RT can latch the closest hand to the floor or a side wall when within reach.
- Right-stick direction aims both arms. Stick distance from center controls reach: center tucks the arms in, edge extends them. Elbows use two-bone IK-style positioning; hand movement remains damped and speed-limited.
- In pogo mode, extending/aiming the arms adds a small upper-body counter-pull to help the rider lean toward or away from the pogo.
- Start opens pause; Back restarts the level. Pause menu has Resume, Controls, and Leave Level.
- All injury and explosion effects remain bloodless.

## Status

The code has not yet been compiled or run on Xbox 360. The first XDK build is still an integration test.