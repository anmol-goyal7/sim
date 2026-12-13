# learning sim

This is where I learn physics simulation in C++: MuJoCo for robot models, and from-scratch simulators following Matthias Müller's Ten Minute Physics.

Stack: C++17, MuJoCo, raylib, Eigen, CMake, Emscripten, Arch Linux

The Ten Minute Physics sims also run in the browser, compiled to WebAssembly: [anmol-goyal7.github.io/#demos](https://anmol-goyal7.github.io/#demos)

## Latest: 03 billiards

![billiards](media/03_billiards.gif)

30 balls of random size bouncing off the walls and each other, with momentum conserved in every collision and a slider for the restitution (1 = perfectly elastic, 0 = fully inelastic).

[Run it in the browser](https://anmol-goyal7.github.io/demos/billiards/)

## Simulations

| # | Simulation | Code | Video | Browser |
|---|---|---|---|---|
| 01 | Cannonball 2D | [tenmin/01_cannonball2d](tenmin/01_cannonball2d) | [mp4](media/01_cannonball2d.mp4) | [run it](https://anmol-goyal7.github.io/demos/cannonball2d/) |
| 02 | Cannonball 3D | [tenmin/02_cannonball3d](tenmin/02_cannonball3d) | [mp4](media/02_cannonball3d.mp4) | [run it](https://anmol-goyal7.github.io/demos/cannonball3d/) |
| 03 | Billiards | [tenmin/03_billiards](tenmin/03_billiards) | [mp4](media/03_billiards.mp4) | [run it](https://anmol-goyal7.github.io/demos/billiards/) |

In the browser, `esc` stops a sim; reload the page to start it again.

## Building

Native, into `build/`:

```bash
cmake -S . -B build
cmake --build build
./build/tenmin_03_billiards
```

Needs MuJoCo in `~/tools/mujoco` (or `-DMUJOCO_DIR=...`), plus raylib and Eigen for `tenmin/` (`sudo pacman -S raylib eigen`).

Web, into `build-web/` (one `.html`, `.js` and `.wasm` per sim):

```bash
scripts/build_web.sh
python -m http.server -d build-web 8000   # then open localhost:8000/03_billiards.html
```

Needs Emscripten: [emsdk](https://emscripten.org/docs/getting_started/downloads.html) in `~/tools/emsdk`, or `sudo pacman -S emscripten`. raylib is downloaded and built for the web, Eigen is just an include path, and the code is the same as the native build: `-sASYNCIFY` lets the plain `while (!WindowShouldClose())` loops run in the browser.

## Layout

- `tenmin/` - Ten Minute Physics episodes, one folder each, written from scratch
- `sims/` - MuJoCo sims
- `media/` - a GIF and an MP4 of each simulation
- `scripts/record.sh` - records a simulation into `media/`
- `scripts/build_web.sh` - builds the `tenmin/` sims for the browser into `build-web/`
- `scripts/web_shell.html` - the page each web build is wrapped in
