# StarCHIP-8
Next generation successor to Hyper BandCHIP with the compile-time core selection system being the main focus as well as behaviors/quirks/modifiers that can be compiled in through the CMake build system.  Multiple renderers can be compiled in depending on what kind they are.

## Requirements for Compiling
- [Cmake](https://www.cmake.org/download/) (At least 3.28 required)
- [fmt](https://github.com/fmtlib/fmt)
- [GLEW](http://glew.sourceforge.net) (Necessary for OpenGL 2.1 and/or OpenGL 3.3 renderer support)
- [SDL3](https://github.com/libsdl-org/SDL/releases/) (Latest stable development versions should work fine)
- [libmsbtfont](https://github.com/Bandock/libmsbtfont) (Minimum is 0.2.1, though should compile with/use the latest build)
- C++ Compiler with C++23 Support (Uses Expected, Concept, and other features)

## Current Renderer Support
- OpenGL 2.1 (Work In Progress)
- OpenGL 3.3 (Work In Progress)
- OpenGL ES 2.0 (Work In Progress)
- OpenGL ES 3.0 (Work In Progress)

## Current Core Support
- CHIP-8 (Work In Progress)
- CHIP-8X (Work In Progress)

## How to use (Heavily work in progress)
