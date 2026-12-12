# learning sim

This is where I learn physics simulation in C++: MuJoCo for robot models, and from-scratch simulators following Matthias Müller's Ten Minute Physics.

Stack: C++17, MuJoCo, raylib, Eigen, CMake, Arch Linux

## Latest: 01 cannonball 2D

![cannonball 2D](media/01_cannonball2d.gif)

A ball under gravity, integrated with symplectic Euler, bouncing off the floor and walls.

## Simulations

| # | Simulation | Code | Video |
|---|---|---|---|
| 01 | Cannonball 2D | [tenmin/01_cannonball2d](tenmin/01_cannonball2d) | [mp4](media/01_cannonball2d.mp4) |

## Layout

- `tenmin/` - Ten Minute Physics episodes, one folder each, written from scratch
- `sims/` - MuJoCo sims
- `media/` - a GIF and an MP4 of each simulation
- `scripts/record.sh` - records a simulation into `media/`
