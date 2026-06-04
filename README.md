# Trader

## Pre-requisites

To build the project, you need to have the following installed:
* C++ compiler (e.g., g++)
* Minimum C++20 support
* CMake (version 3.28+ recommended)
* Conan 2.x

ImGui core is linked from Conan (`imgui::imgui`).
ImGui GLFW/OpenGL3 backend sources are compiled locally from `external/imgui/backends`.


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

## Testing (Catch2 v3)

The project uses Catch2 for unit and business-case style tests.

Run tests via CTest:

```bash
ctest --preset conan-debug --output-on-failure
```

If your local machine has preset conflicts, you can run CTest directly from the build folder:

```bash
ctest --test-dir build/catch2-debug --output-on-failure
```

Run a specific test group directly from the test binary:

```bash
./build/Debug/Trader/Trader_tests [unit]
./build/Debug/Trader/Trader_tests [core]
```

## Local persistent storage (first step)

The app now initializes a local SQLite database at startup:

- DB file: `data/trader.db`
- Migration metadata table: `schema_migrations`
- Domain table (first example): `transactions`

Migrations are versioned and applied automatically in order by `MigrationRunner`.
This keeps schema updates deterministic and easy to review in source control.

### Backup

For local backup, copy the SQLite file:

```bash
cp data/trader.db data/trader.db.bak
```

### Path to central storage later

The code keeps DB access behind a storage layer (`trader::storage`).
To move to central storage later, keep the domain/service layer stable and replace the storage adapter:

1. Add a backend service (REST/gRPC)
2. Use PostgreSQL (or similar) behind that service
3. Reuse the same migration concept server-side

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

## Managing ImGui backends

The ImGui GLFW and OpenGL3 backend sources are stored locally under `external/imgui/backends/`:

```
external/imgui/backends/
├── imgui_impl_glfw.cpp
├── imgui_impl_glfw.h
├── imgui_impl_opengl3.cpp
├── imgui_impl_opengl3.h
└── imgui_impl_opengl3_loader.h
```

These files are compiled directly into the Trader executable and allow ImGui to work with GLFW windows and OpenGL3 rendering contexts.

### Updating ImGui backends

If you need to update the ImGui backends (e.g., when upgrading ImGui version):

1. Download the latest ImGui source from [https://github.com/ocornut/imgui](https://github.com/ocornut/imgui)
2. Copy the backend files from `imgui/backends/` to your local `external/imgui/backends/`:
   ```bash
   cp <imgui-repo>/backends/imgui_impl_glfw.* external/imgui/backends/
   cp <imgui-repo>/backends/imgui_impl_opengl3.* external/imgui/backends/
   ```
3. Reconfigure and rebuild:
   ```bash
   cmake --preset conan-debug
   cmake --build --preset conan-debug
   ```

### Why local backends?

The Conan `imgui` package provides the core library but not the backend implementations.  
By keeping backends locally, you maintain full control over which platform and rendering API implementations are compiled into your project.
