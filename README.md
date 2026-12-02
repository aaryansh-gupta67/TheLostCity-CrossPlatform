# THE LOST CITY — Core Repair

This repository currently contains the repaired C++20 game-state and save/load core extracted from the supplied project archive.

**Scope:** This is not yet the complete playable 3D game. The supplied archive did not include the renderer, platform entry point, or `SwiftBridge` implementation. The CMake project therefore builds `LostCityCore` as a static library and runs the included core tests.

## Build

```bash
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

The game core stores world saves in `Saved Worlds/World1.sav` and `Saved Worlds/World2.sav` relative to the process working directory.
