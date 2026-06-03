# Trader

## Pre-requisites

To build the project, you need to have the following installed:
* C++ compiler (e.g., g++)
* Minimum C++20 support
* CMake (version 3.28+ recommended)
* Conan 2.x

ImGui core is linked from Conan (`imgui::imgui`).
ImGui GLFW/OpenGL3 backend sources are compiled from the same Conan package under `res/bindings`.


In the IDE, the build directories are set to `build/Debug` for debug and `build/Release` for release.

## Setup build directories

Check if build directory exist, if not create them:
```bash
mkdir build
``` 

## Install Conan dependencies
Create/update the default profile first:
```bash
conan profile detect --force
```

For debug build:
```bash
conan install . \
    --output-folder=build \
    --build=missing \
    --settings=build_type=Debug
```

## Configure and build
Use the Conan-generated debug preset:
```bash
cmake --preset conan-debug
```
```bash
cmake --build --preset conan-debug
```

## Cleanup and regenerate
If you want to start from a clean state, remove the generated files and folders:

```bash
rm -rf build
rm -f CMakeUserPresets.json
```

Then regenerate the Conan files and reconfigure CMake:

```bash
conan install . \
    --output-folder=build \
    --build=missing \
    --settings=build_type=Debug
```

```bash
cmake --preset conan-debug
cmake --build --preset conan-debug
```

### Cleanup checklist
- Remove `build/`
- Remove `CMakeUserPresets.json`
- Run `conan install . --output-folder=build --build=missing --settings=build_type=Debug`
- Run `cmake --preset conan-debug`
- Run `cmake --build --preset conan-debug`

