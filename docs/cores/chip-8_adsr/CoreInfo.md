# CHIP-8 ADSR

## Specifications
Parent Extension(s):  CHIP-8
Address Range:  0x000-0xFFF
RAM:  4KB
Color Support:  1-bit
Resolution:  64x32
Sound Generator Model:  Tone

## Description
This extension builds upon the original CHIP-8 by adding ADSR (Attack, Decay, Sustain, and Release) capabilities to allow use of an envelope generator for volume control.  New as well as existing extensions may use this as a base.

## Added Feature Support
- ADSR (Attack, Decay, Sustain, and Release)

## Added Register Support
- Attack Timer
- Decay Timer
- Sustain Level

## Core Documentation
[ADSR Operations](ADSR_Operations.md)
[Instruction Reference](InstructionRef.md)