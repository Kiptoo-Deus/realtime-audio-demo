# CMakeLists.txt - Line-by-Line Explanation

## Build Configuration

```cmake
cmake_minimum_required(VERSION 3.15)
```
Specifies that this project requires CMake version 3.15 or higher. This ensures we have access to modern CMake features.

```cmake
project(AudioDemo)
```
Names the project "AudioDemo". This is required by CMake and helps identify the project in build outputs.

```cmake
set(CMAKE_CXX_STANDARD 17)
```
Sets the C++ standard to C++17, enabling modern C++ features like structured bindings, if-constexpr, and more.

---

## Finding Dependencies

```cmake
find_package(PkgConfig REQUIRED)
```
Loads the PkgConfig CMake module, which is required to use pkg-config for finding libraries. The `REQUIRED` keyword makes the build fail if PkgConfig isn't available.

```cmake
pkg_check_modules(PORTAUDIO REQUIRED portaudio-2.0)
```
Uses pkg-config to find the PortAudio library (version 2.0).
- `PORTAUDIO`: prefix for variables that will be created (e.g., `PORTAUDIO_INCLUDE_DIRS`)
- `REQUIRED`: makes the build fail if PortAudio isn't found
- `portaudio-2.0`: the pkg-config package name to search for

This command creates several variables:
- `PORTAUDIO_INCLUDE_DIRS`: directories containing PortAudio headers
- `PORTAUDIO_LIBRARIES`: libraries to link against
- `PORTAUDIO_LIBRARY_DIRS`: directories containing the libraries

---

## Building the Executable

```cmake
add_executable(audio_demo main.cpp)
```
Creates an executable target named "audio_demo" from the source file main.cpp.

```cmake
target_include_directories(audio_demo PRIVATE ${PORTAUDIO_INCLUDE_DIRS})
```
Adds PortAudio's include directories to the audio_demo target.
- `PRIVATE`: these include directories are only for building audio_demo, not for targets that depend on it
- `${PORTAUDIO_INCLUDE_DIRS}`: expands to the include paths found by pkg-config

```cmake
target_link_libraries(audio_demo ${PORTAUDIO_LIBRARIES})
```
Links the PortAudio libraries to the audio_demo executable. This ensures the PortAudio library is linked when building the final executable.

```cmake
target_link_directories(audio_demo PRIVATE ${PORTAUDIO_LIBRARY_DIRS})
```
Adds the directories where PortAudio libraries are located to the linker search path.
- `PRIVATE`: these directories are only for linking audio_demo
- `${PORTAUDIO_LIBRARY_DIRS}`: expands to the library paths found by pkg-config

---

## Summary

This CMakeLists.txt file:
1. Sets up a C++17 project
2. Finds the PortAudio library using pkg-config
3. Creates an executable from main.cpp
4. Configures include paths and links PortAudio to the executable
