# StarCHIP-8
Next generation successor to Hyper BandCHIP with the compile-time core selection system being the main focus as well as behaviors/quirks/modifiers that can be compiled in through the CMake build system.  Multiple renderers can be compiled in depending on what kind they are.

## Usage
Before switching to the machine, make sure to load a compatible ROM through the 'Load ROM' menu.  Only ROMs that can fit within the allowed RAM space (which is very dependent on the core you select) will show up.  You can navigate through different directories.

You can change the rate instructions are executed by heading over to the 'Machine Options' menu and set the "Instructions Per Second" value up to a certain limit.  Display standard selected at compile time does affect the rates available.  You can adjust the IPS Modifier by a power of 10 to access faster speeds.

Once you load the ROM, select 'Switch to Machine' and then press the 'Return' key to start it.  Press 'Return' again to stop it (which resets everything).  Press 'Escape` to return to the menu (which can be done when it's running or not).  Emulation is safely paused.  When it tries to execute an invalid or machine language instruction, it will crash the emulation and stop it automatically (resetting everything).  At present, there is no debug information support.

## Key Bindings
CHIP-8 Hex Keyboard Layout:
|0|1|2|3|
|-|-|-|-|
|`1`|`2`|`3`|`C`|
|`4`|`5`|`6`|`D`|
|`7`|`8`|`9`|`E`|
|`A`|`0`|`B`|`F`|

Current Key Bindings for Keypad 1:
|0|1|2|3|
|-|-|-|-|
|`1`|`2`|`3`|`4`|
|`Q`|`W`|`E`|`R`|
|`A`|`S`|`D`|`F`|
|`Z`|`X`|`C`|`V`|

## Current Renderer Support
- OpenGL 3.3

## Future Renderer Support
- OpenGL 2.1
- OpenGL ES 3.0
- OpenGL ES 2.0

## Current Core Support
- CHIP-8

## Future Core Support
- CHIP-8 ADSR
- CHIP-8X
- SuperCHIP V1.1
- XO-CHIP

## Current Modifier Support
- VIP VF Reset
- CHIP-48 Shift
- CHIP-48 Load/Store
- VIP Display Interrupt
- VIP Clipping

## Current Low Resolution Font Support
- COSMAC VIP

## Current High Resolution Font Support

## Requirements for Compiling
- [CMake](https://www.cmake.org/download/) (At least 3.28 required)
- [fmt](https://github.com/fmtlib/fmt)
- [GLEW](http://glew.sourceforge.net) (Necessary for OpenGL 2.1 and/or OpenGL 3.3 renderer support)
- [SDL3](https://github.com/libsdl-org/SDL/releases/) (Latest stable development versions should work fine)
- [libmsbtfont](https://github.com/Bandock/libmsbtfont) (Minimum is 0.2.1, though should compile with/use the latest build)
- C++ Compiler with C++23 Support (Uses Expected, Concepts, and other features)