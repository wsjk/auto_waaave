# auto_waaave
audio reactive version of waaave_pool


## Randomizer

Steps through random values for the knobs you choose, on top of their current
position or motion recording. The pattern repeats every 8 seconds at 30 fps.

| Lit band buttons | Knobs do |
|---|---|
| Low + Mid (CC 43 + 44) | how far each knob strays. Center, or zero on one-way knobs, is off |
| Mid + High (CC 44 + 42) | CC 16: 4, 8, 16 or 32 steps. CC 17: jump to slide. CC 23: pick one of 127 patterns. All the way left is off |

A knob takes over once it passes the stored value. Parameter reset (CC 59) turns
the randomizer off.
