# learning sim

This is where I learn physics simulation in C++: MuJoCo for robot models, and from-scratch simulators following Matthias Müller's Ten Minute Physics.

Stack: C++17, MuJoCo, raylib, Eigen, CMake, Arch Linux

## Latest: 03 billiards

![billiards](media/03_billiards.gif)

30 balls of random size bouncing off the walls and each other, with momentum conserved in every collision and a slider for the restitution (1 = perfectly elastic, 0 = fully inelastic).

## Simulations

| # | Simulation | Code | Video |
|---|---|---|---|
| 01 | Cannonball 2D | [tenmin/01_cannonball2d](tenmin/01_cannonball2d) | [mp4](media/01_cannonball2d.mp4) |
| 02 | Cannonball 3D | [tenmin/02_cannonball3d](tenmin/02_cannonball3d) | [mp4](media/02_cannonball3d.mp4) |
| 03 | Billiards | [tenmin/03_billiards](tenmin/03_billiards) | [mp4](media/03_billiards.mp4) |

## Layout

- `tenmin/` - Ten Minute Physics episodes, one folder each, written from scratch
- `sims/` - MuJoCo sims
- `media/` - a GIF and an MP4 of each simulation
- `scripts/record.sh` - records a simulation into `media/`
