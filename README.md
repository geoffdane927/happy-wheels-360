# Happy Wheels 360

A native Xbox 360 2D physics-platformer prototype inspired by the ragdoll obstacle-course feel of Happy Wheels, with non-graphic, cartoon-style impacts.

## Initial implementation

- Verlet point-mass integration with fixed-step simulation, damping, gravity, constraints, and collision hooks.
- A lightweight Direct3D 9-style 2D renderer for Xbox 360 (colored primitives and line segments; no external assets required).
- A pogo-stick rider built from constrained Verlet particles and rendered as a simple stick-figure character.
- Xbox 360 controller input for movement, pogo compression/extension, restart, and pause.

## Target

Native Xbox 360 XDK C++ project. The platform layer uses the Xbox 360 XDK Direct3D device and XInput interfaces. This is an engine/gameplay scaffold, not yet a complete level editor or full Happy Wheels clone.

## Controls (initial)

- Left stick / D-pad: lean and move the rider.
- A: compress/release the pogo spring.
- Start: pause.
- Back: reset the rider.

## Build status

The repository is being scaffolded from an empty initial commit. Build with the Xbox 360 XDK toolchain; desktop compilation is not the target for this first pass.
