# learning sim

This is where I learn physics simulation in C++: MuJoCo for robot models, and from-scratch simulators following Matthias Müller's Ten Minute Physics.

Stack: C++17, MuJoCo, raylib, Eigen, CMake, Arch Linux

## Latest: 02 cannonball 3D

![cannonball 3D](media/02_cannonball3d.gif)

The cannonball in 3D: gravity, symplectic Euler, and bounces off the floor and four walls of a 20 m box, with an orbiting camera.

## Simulations

| # | Simulation | Code | Video |
|---|---|---|---|
| 01 | Cannonball 2D | [tenmin/01_cannonball2d](tenmin/01_cannonball2d) | [mp4](media/01_cannonball2d.mp4) |
| 02 | Cannonball 3D | [tenmin/02_cannonball3d](tenmin/02_cannonball3d) | [mp4](media/02_cannonball3d.mp4) |

## Layout

- `tenmin/` - Ten Minute Physics episodes, one folder each, written from scratch
- `sims/` - MuJoCo sims
- `media/` - a GIF and an MP4 of each simulation
- `scripts/record.sh` - records a simulation into `media/`
