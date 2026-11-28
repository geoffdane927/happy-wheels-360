# Building the Xbox 360 prototype

This repository targets the native Xbox 360 XDK.

## Visual Studio solution

Open `HappyWheels360.sln` in Visual Studio 2010. The solution contains the `HappyWheels360.vcxproj` native Xbox 360 application project, with Debug and Release configurations and all current source/header files already included. The output target is named `default` so the XDK build produces `default.xex`.

The project expects the legacy Xbox 360 XDK Visual C++ platform integration and `%XEDK%` environment variable. It links against the Xbox 360 XDK libraries (`d3d9`, `xapilib`, `xboxkrnl`, and `xbdm`). The pre-build step invokes `$(XEDK)\\bin\\win32\\fxc.exe` to compile the two HLSL source files into Xenon shader microcode headers under the intermediate build directory; the game does not compile shaders at runtime and does not link `d3dx9.lib`. If your XDK stores `fxc.exe` in a different folder, update the two pre-build command paths in the project. Use the headers, compiler, and libraries from that same XDK installation; do not substitute desktop DirectX/XInput libraries. Opening the solution does not install the missing Xbox 360 platform integration.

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