# CHIP-8 ADSR Operations

## Initial ADSR Register State
Attack Timer:  0
Decay Timer:  0
Sound Timer (Functions as the Release Timer):  0
Sustain Level:  255

## Steps to Start ADSR
1.  Set the Attack Timer (Optional; must be set before the Sound Timer if you want to use it beforehand)
2.  Set the Decay Timer (Optional; must be set before the Sound Timer if you want to use it beforehand)
3.  Set the Sustain Level (Optional; does affect Decay and Sustain states)
4.  Set the sound generator to Release or Sustain Mode (Optional)
5.  Set the Sound Timer to turn on the sound with ADSR enabled (Required)

Note:  Order mostly doesn't matter though you must always set the Sound Timer to start it.  Setting the Sound Timer while in a state other than Attack will move back to the Attack state.

## ADSR Operations
1.  Starts at the Attack State even when the Attack Timer is set to 0.  Uses the Attack Timer it started out with to affect the Attack Rate to move towards maximum volume.
2.  Moves to the Decay State when the Attack Timer is at 0; even when the Decay Timer is at 0.  Uses the Decay Timer it started out with to affect the Decay Rate to move towards the sustain level.
3.  Moves to the Sustain State when the Decay Timer is at 0.  Maintains volume at the sustain level.
4.  Moves to the Release State when the sound generator is set to Release Mode.  Uses the Sound Timer it started out with to affect the Release Rate to move towards zero volume.
5.  Moves to the Off State once the Sound Timer is at 0.

## Formulas
Attack Rate:  `((1.0f / float(Set Attack Timer) / float(Samples Per Tick)) * (1.0f - Current Volume))`

Decay Rate:  `((1.0f / float(Set Decay Timer) / float(Samples Per Tick)) * (1.0f - (float(Sustain Level) / 255.0f)))`

Release Rate:  `((1.0f / float(Set Sound Timer) / float(Samples Per Tick)) * (float(Sustain Level) / 255.0f))`

Samples Per Tick:  `Target Audio Sample Rate / Frames Per Second`