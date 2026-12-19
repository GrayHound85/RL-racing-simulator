# RL Racing Simulator

A racing simulator I'm building from scratch in C++20. The goal is to design my own tracks, train AI drivers with reinforcement learning and then race against them.

The main reason for the project is to get a much deeper understanding of modern C++. So I'm writing the car physics, neural networks and training algorithm (PPO) myself rather than using a physics engine or a machine learning library.

## Where it's at

This is still early on. There is no window or AI yet, just the physics and the tests for it.

Working now:

- A 2D car model with throttle, brakes, drag and steering
- A grip limit, so the car runs wide if it takes a corner too fast
- A fixed timestep, with a test that the same inputs always give exactly the same result
- A small demo that runs in the terminal

Next up is a 2D window where you can drive the car around a track with the keyboard. The full plan is in the [roadmap](project_plan_Roadmap.md).

## Building it

You will need:

- Git
- CMake 3.23 or newer
- A C++20 compiler (I use GCC on Linux, I haven't tried it on Windows or macOS)

Clone the repo, then run these from inside its folder:

```bash
cmake --preset debug
cmake --build --preset debug
```

The first build needs an internet connection and takes a bit longer, since it downloads and compiles Catch2 (the testing library).

There is also a `release` preset, which is optimised and leaves out the extra memory checks that the debug build has. To use it swap `debug` for `release` in any of the commands here.

## Running the demo

```bash
./build/debug/apps/demo/race_demo
```

This drives the car for 10 seconds at full throttle with a bit of steering, then prints where it ended up:

```text
Simulation complete
Simulated time: 10 s
Position: (-89.9034, 44.042)
Speed: 31.6137 m/s
Heading: 3.9083 radians
```

## Running the tests

```bash
ctest --preset debug
```

The tests check the physics against answers that can be worked out by hand. For example the top speed should be where drag cancels out the engine (50 m/s), and constant steering should drive a circle of a known radius.

## How it's laid out

| Folder | What's in it |
|---|---|
| `include/race` | Header files |
| `src/core` | Maths shared by the rest of the project |
| `src/sim` | The car physics |
| `apps/demo` | The terminal demo |
| `tests` | Tests for core and sim |

The physics is its own library and doesn't know about anything built on top of it, so it can run without a window. This matters for later, since training an AI means running the simulation a huge number of times.
