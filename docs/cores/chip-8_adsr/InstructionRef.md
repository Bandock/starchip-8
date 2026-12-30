# CHIP-8 ADSR Instruction Reference

|Opcode |Instruction Name |Operation |
|-------|-----------------|----------|
|00F0|Sound Release Mode|Sets the sound generator to Release Mode|
|00F1|Sound Sustain Mode|Sets the sound generator to Sustain Mode|
|FX18|Set Sound Timer|Sets the sound timer to VX; functions as the release timer; also affects the Release Rate; starts the ADSR|
|FX19|Set Attack Timer|Sets the attack timer to VX; also affects the Attack Rate|
|FX1A|Set Decay Timer|Sets the decay timer to VX; also affects the Decay Rate|
|FX1B|Set Sustain Level|Sets the sustain level to VX; affects the target sustain level|