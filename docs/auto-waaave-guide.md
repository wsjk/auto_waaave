<!-- Made by guide/make_guide.py from guide/content.py. Edit content.py instead. -->

# auto waaave

User guide: video feedback, audio reactivity, motion looper and randomizer

Also as [PDF](auto-waaave-guide.pdf) to print and [web page](auto-waaave-guide.html) to download and open.

![Hue-cycling feedback spiral](guide/img/rainbow.jpg)

## About this guide

Controls are shown on a drawing of the nanoKONTROL2. **Numbered dots** match the numbered steps. Yellow knobs and sliders show the position to set.

### Actions

1. **TAP** Press and release a button. Buttons are toggles: lit is on.
2. **TURN** Turn a knob.
3. **SLIDE** Move a slider.
4. **LOOK** Check the output.

### Notation

| Notation | Meaning |
| --- | --- |
| `KNOB 1 LUMA KEY` | knob 1, counted from the left, and its parameter |
| `SLIDER 3 Z` | slider 3, counted from the left, and its parameter |
| `M8` | the M button next to slider 8. S, M and R are the solo, mute and record buttons |
| `◀◀ LOW` | a transport button and its function |
| 10 o'clock | knob pointer position. 12 o'clock is the center |

> **! PHOTOSENSITIVITY WARNING**
>
> Some settings strobe at up to 30 frames per second, which can trigger seizures in people with photosensitive epilepsy. Warn your audience, and stop if anyone feels unwell.

# Part 1: Basics

Signal flow, controller layout, startup, and how knobs pick up stored values.

## Signal flow

auto waaave is a video feedback processor. It keeps the last 60 output frames in a **delay line**. For each new frame, it reads one stored frame, transforms it, and combines it with the live input. The result goes to the screen and back into the delay line, 30 times a second.

| Input | Feedback, no transform | Feedback with Z, rotate and hue offset |
|---|---|---|
| ![Input](guide/img/plain.jpg) | ![Feedback, no transform](guide/img/trails.jpg) | ![Feedback with Z, rotate and hue offset](guide/img/rainbow.jpg) |

### Order of processing

| Stage | Controls |
| --- | --- |
| 1. Read a stored frame | `SLIDER 8 DELAY` |
| 2. Transform its coordinates | `SLIDER 1 X` `SLIDER 2 Y` `SLIDER 3 Z` `SLIDER 4 ROTATE`, mirrors and wrap |
| 3. Change its color | `KNOB 3 HUE` `KNOB 4 SATURATION` `KNOB 5 BRIGHTNESS` `SLIDER 5 HUE MOD` `SLIDER 6 HUE OFFSET` `SLIDER 7 HUE LFO`, inverts |
| 4. Combine it with the input | `KNOB 2 MIX`, then `KNOB 1 LUMA KEY` |
| 5. Blend in the previous output frame | `KNOB 6 TEMPORAL MIX` `KNOB 7 TEMPORAL RES` |
| 6. Sharpen, display and store | `KNOB 8 SHARPEN` |

> **★ CHANGES ACCUMULATE**
>
> Each transform is applied again on every pass through the loop. A 1% zoom per pass doubles the size in about 70 passes. Small settings are usually enough.

## Controller layout

The app is controlled by a Korg **nanoKONTROL2**, which has 8 knobs, 8 sliders and three buttons per channel, plus transport buttons. Channels are numbered 1 to 8 from the left.

![The nanoKONTROL2 with its eight channels numbered](guide/img/controller-5-2.svg)

| Knob | Effect on the feedback | Slider | Effect on the feedback |
| --- | --- | --- | --- |
| `KNOB 1 LUMA KEY` | keys it into dark parts of the input | `SLIDER 1 X` | horizontal displacement |
| `KNOB 2 MIX` | crossfades input and feedback | `SLIDER 2 Y` | vertical displacement |
| `KNOB 3 HUE` | hue multiplier | `SLIDER 3 Z` | zoom |
| `KNOB 4 SATURATION` | saturation multiplier | `SLIDER 4 ROTATE` | rotation |
| `KNOB 5 BRIGHTNESS` | brightness multiplier | `SLIDER 5 HUE MOD` | limits the hue range |
| `KNOB 6 TEMPORAL MIX` | blends in the previous output frame | `SLIDER 6 HUE OFFSET` | adds a constant to hue |
| `KNOB 7 TEMPORAL RES` | saturation and brightness boost of that frame | `SLIDER 7 HUE LFO` | hue shift that depends on hue |
| `KNOB 8 SHARPEN` | sharpens the output | `SLIDER 8 DELAY` | delay time |

- **Unipolar controls:** `KNOB 1 LUMA KEY` `KNOB 7 TEMPORAL RES` `KNOB 8 SHARPEN` `SLIDER 5 HUE MOD` `SLIDER 8 DELAY` run from 0 to maximum. Zero is fully left or down.
- **Bipolar controls:** All others run from negative to positive. Zero is at the center.

## Startup and first patch

1. **DO** Connect the display, video input and controller.
2. **DO** Connect power last. The MIDI controller is only detected at startup.
3. **LOOK** After a minute or two the app starts and shows the input.
4. **TAP** Turn off any lit buttons.

### Basic luma key feedback

![Knob 1 at 10 o'clock](guide/img/controller-6-3.svg)

1. **TURN** `KNOB 1 LUMA KEY` fully left, then to 10 o'clock.
2. **LOOK** Move a bright object against a dark background. It leaves trails.
3. **TAP** `◀ TRACK` clears the delay line.

| `KNOB 1 LUMA KEY` fully left | `KNOB 1 LUMA KEY` at 10 o'clock |
|---|---|
| ![KNOB 1 LUMA KEY fully left](guide/img/plain.jpg) | ![KNOB 1 LUMA KEY at 10 o&#x27;clock](guide/img/trails.jpg) |

> **★ HOW THE KEY WORKS**
>
> Input pixels darker than the `KNOB 1 LUMA KEY` threshold are replaced with feedback. Brighter pixels show the input. High-contrast input works best.

> **! OUTPUT FROZEN**
>
> The threshold is above the brightness of the whole input, so only feedback is shown. Turn `KNOB 1 LUMA KEY` left.

## Pickup and reset

Every parameter has a stored value, which can differ from the physical knob position after a startup, a reset or a mode change. To avoid jumps, a control has **no effect until it reaches or passes the stored value**. This is called pickup.

- **Unipolar, after a reset:** The stored value is 0. Turn fully left (or down), then up.
- **Bipolar, after a reset:** The stored value is 0. Move through the center.

If you don't know the stored value, sweep the control across its whole range.

### Full reset

![The two TRACK buttons](guide/img/controller-7-5.svg)

1. **TAP** Turn off all lit buttons.
2. **TAP** `TRACK ▶` on. All parameters, audio and video amounts, the motion loop and the randomizer are reset.
3. **TAP** `TRACK ▶` off.
4. **TAP** `◀ TRACK` clears the delay line.

> **! RESET AND CLEAR TRIGGER WHEN TURNED ON**
>
> If the button is already lit, tap it twice. `◀ TRACK` also needs a message from another control before it works a second time.

> **★ WHAT RESET DOESN'T CHANGE**
>
> Reset leaves the toggles (range, mirror, wrap, invert) as they are. Turn those off by hand.

# Part 2: Feedback controls

Geometry, color, mix, temporal filter, delay and edge modes, followed by six example patches.

## Geometry

Set up a luma key first (`KNOB 1 LUMA KEY` at 10 o'clock), then move one slider slightly off center.

- **`SLIDER 3 Z`:** Zoom. Below center the feedback expands, above center it shrinks. 0.95 to 1.05 per pass.
- **`SLIDER 4 ROTATE`:** Rotation around the center of the frame. ±18° per pass.
- **`SLIDER 1 X`:** Horizontal displacement. ±1% of the width per pass.
- **`SLIDER 2 Y`:** Vertical displacement. ±1% of the height per pass.

### Range buttons

The S, M and R buttons multiply the range of sliders 1 to 4.

![Slider 4 and its S, M and R buttons](guide/img/controller-9-5.svg)

| none: ×1 | S: ×2 | M: ×5 | R: ×10 |
|---|---|---|---|
| ![none: ×1](guide/img/spin0.jpg) | ![S: ×2](guide/img/spinS.jpg) | ![M: ×5](guide/img/spinM.jpg) | ![R: ×10](guide/img/spinR.jpg) |

> **! RANGE BUTTONS APPLY ON THE NEXT SLIDER MOVE**
>
> Move the slider after changing its range. If more than one is lit, the largest range is used.

**★ TRY IT: Exercises**

- [ ] Build a zoom tunnel with `SLIDER 3 Z` alone.
- [ ] Compare `SLIDER 4 ROTATE` at the same position with S, M and R.

## Color

Color controls act on the feedback in HSB. They are easiest to see with some `SLIDER 3 Z` or `SLIDER 4 ROTATE`, which separates the passes.

- **`SLIDER 6 HUE OFFSET`:** Adds a constant to hue on each pass. Produces full-spectrum cycling.
- **`SLIDER 7 HUE LFO`:** Adds a hue shift that depends on the current hue, so colors cycle unevenly.
- **`SLIDER 5 HUE MOD`:** Wraps hue at a lower maximum, which limits the palette. Has most effect together with `SLIDER 6 HUE OFFSET`.
- **`KNOB 3 HUE`:** Hue multiplier, 0.75 to 1.25.
- **`KNOB 4 SATURATION`:** Saturation multiplier, 0.8 to 1.2.
- **`KNOB 5 BRIGHTNESS`:** Brightness multiplier, 0.8 to 1.2. Below center, trails decay. Above center, they build up to full brightness.
- **`KNOB 8 SHARPEN`:** Sharpens the output before it is stored, so edges are enhanced again on each pass.
- **Range buttons:** Sliders 6 and 7: S ×2, M ×4, R ×8.

| `SLIDER 6 HUE OFFSET` | `SLIDER 6 HUE OFFSET` and `SLIDER 5 HUE MOD` | `SLIDER 6 HUE OFFSET` and `KNOB 8 SHARPEN` |
|---|---|---|
| ![SLIDER 6 HUE OFFSET](guide/img/rainbow.jpg) | ![SLIDER 6 HUE OFFSET and SLIDER 5 HUE MOD](guide/img/gold.jpg) | ![SLIDER 6 HUE OFFSET and KNOB 8 SHARPEN](guide/img/neon.jpg) |

> **★ HUE MOD RANGE IS INVERTED**
>
> `SLIDER 5 HUE MOD` has its widest range with no button lit. S, M and R reduce it to ½, ⅓ and ¼.

`MARKER SET`, `◀ MARKER` and `MARKER ▶` invert brightness, saturation and hue. See **Combined toggles**.

## Mix

`KNOB 2 MIX` crossfades the whole frame between input and feedback, regardless of brightness. The luma key is applied after it.

![Knob 2 at 2 o'clock](guide/img/controller-11-2.svg)

1. **TURN** `KNOB 2 MIX` through the center to pick it up.
2. **TURN** Right, to 2 o'clock: 90% feedback, 10% input. Long, translucent trails.
3. **TURN** Left, to 10 o'clock: negative mix. Feedback is **subtracted**, which gives alternating stripes and strobing.

| `KNOB 2 MIX` at 2 o'clock | `KNOB 2 MIX` at 10 o'clock |
|---|---|
| ![KNOB 2 MIX at 2 o&#x27;clock](guide/img/mixblend.jpg) | ![KNOB 2 MIX at 10 o&#x27;clock](guide/img/mixstripes.jpg) |

| Position | Mix | Result |
| --- | --- | --- |
| fully left | -2 | strong subtraction, strobing |
| 12 o'clock | 0 | input only |
| 1 o'clock | 0.5 | equal parts |
| just past 2 o'clock | 1 | feedback only |
| fully right | 2 | input is subtracted, output goes to black |

> **! BLACK OUTPUT OR STROBING**
>
> Black: `KNOB 2 MIX` is past the feedback-only point, so turn it back to 2 o'clock. Strobing: both `KNOB 2 MIX` and `KNOB 6 TEMPORAL MIX` strobe when they are negative.

## Temporal filter

The temporal filter blends the previous output frame into the current one. That frame is not transformed, and `SLIDER 8 DELAY` has no effect on it.

- **`KNOB 6 TEMPORAL MIX`:** Amount, -1.1 to 1.1. Positive values blur motion. Negative values give stripes and strobing.
- **`KNOB 7 TEMPORAL RES`:** Resonance: raises the saturation and brightness of the previous frame. No effect while `KNOB 6 TEMPORAL MIX` is 0.

### With hue cycling

![Temporal filter with hue cycling](guide/img/controller-12-4.svg)

1. **TURN** `KNOB 1 LUMA KEY` to 10 o'clock.
2. **SLIDE** `SLIDER 3 Z` to 25%.
3. **SLIDE** `SLIDER 6 HUE OFFSET` to 60%.
4. **TURN** `KNOB 7 TEMPORAL RES` to 12 o'clock.
5. **TURN** `KNOB 6 TEMPORAL MIX` to 2 o'clock for smooth gradients, or 9 o'clock for stripes.

| `KNOB 6 TEMPORAL MIX` only | `KNOB 6 TEMPORAL MIX` and `KNOB 7 TEMPORAL RES` | positive, hue cycling | negative, hue cycling |
|---|---|---|---|
| ![KNOB 6 TEMPORAL MIX only](guide/img/smearlong.jpg) | ![KNOB 6 TEMPORAL MIX and KNOB 7 TEMPORAL RES](guide/img/smearboost.jpg) | ![positive, hue cycling](guide/img/smearcloud.jpg) | ![negative, hue cycling](guide/img/smearzebra.jpg) |

## Delay and feedforward

`SLIDER 8 DELAY` sets which stored frame is read, from the previous frame up to 60 frames (**2 seconds**) back.

| `SLIDER 8 DELAY` at 0: continuous trail | `SLIDER 8 DELAY` at 70%: separate copies | Feedforward: single echo |
|---|---|---|
| ![SLIDER 8 DELAY at 0: continuous trail](guide/img/trails.jpg) | ![SLIDER 8 DELAY at 70%: separate copies](guide/img/clones.jpg) | ![Feedforward: single echo](guide/img/ghostdelay.jpg) |

![Knob 1, slider 8 and button R8](guide/img/controller-13-3.svg)

1. **TURN** `KNOB 1 LUMA KEY` to 10 o'clock.
2. **SLIDE** `SLIDER 8 DELAY` to 70%. Moving objects repeat at that interval.
3. **TAP** `R8` switches to feedforward. Tap again for feedback.

### Feedforward

With `R8` lit, the delay line stores the **input** and not the output. Nothing recirculates, so you get one delayed copy. Try `KNOB 2 MIX` at 1 o'clock.

> **! FEEDFORWARD WIDENS THE RANGES**
>
> It raises hue, saturation and brightness to 0 to 2, and X, Y and Z to ten times their range. These stay in effect after `R8` is turned off, until the app is restarted.

## Mirrors and wrap

These toggles change how the feedback is read across the frame and beyond its edges. With no wrap mode on, anything outside the frame is black.

![The mirror and wrap buttons](guide/img/controller-14-2.svg)

1. **TAP** `▶ PLAY`: horizontal mirror. The left and right halves match.
2. **TAP** `● REC`: vertical mirror. The top and bottom halves match.
3. **TAP** `CYCLE`: toroidal wrap. Content that leaves one edge enters at the opposite one.
4. **TAP** `◀ MARKER`: mirror wrap. Content reflects at the edges. Also inverts saturation.

| Horizontal and vertical mirror | Toroidal wrap with X and Y displacement |
|---|---|
| ![Horizontal and vertical mirror](guide/img/butterfly.jpg) | ![Toroidal wrap with X and Y displacement](guide/img/wrapslide.jpg) |

> **★ PLAY AND REC ARE NOT TRANSPORT CONTROLS**
>
> They are the mirror toggles. Motion recording is on `M8`. See **Motion looper**.

> **! MIRROR WRAP HAS NO EFFECT**
>
> Toroidal wrap takes priority, so turn `CYCLE` off. Wrapping only shows when content crosses an edge.

**★ TRY IT: Exercises**

- [ ] Compare toroidal and mirror wrap with the same `SLIDER 1 X` setting.

## Combined toggles

Each MARKER button switches **two functions at once**. They can't be separated without changing the code.

![The three MARKER buttons](guide/img/controller-15-2.svg)

| Button | Inverts | Second function |
| --- | --- | --- |
| A `MARKER SET` | brightness | **luma key invert**: `KNOB 1 LUMA KEY` keys feedback into bright areas. Turning it right keys **less** |
| B `◀ MARKER` | saturation | **mirror wrap** at the frame edges |
| C `MARKER ▶` | hue | **HD aspect**: scales the input to 16:9 and crops the right side. For widescreen sources that look squeezed |

| `MARKER SET`: feedback inside bright areas | `◀ MARKER`: mirror wrap fills the frame | `MARKER ▶`: 4:3 input stretched and cropped |
|---|---|---|
| ![MARKER SET: feedback inside bright areas](guide/img/brightkey.jpg) | ![◀ MARKER: mirror wrap fills the frame](guide/img/edges.jpg) | ![MARKER ▶: 4:3 input stretched and cropped](guide/img/crop.jpg) |

### Settings for the first two pictures

1. **TAP** `MARKER SET` on. `KNOB 1 LUMA KEY` at 12 o'clock, `SLIDER 3 Z` at 25%, `SLIDER 6 HUE OFFSET` at 58%.
2. **TAP** `MARKER SET` off, `◀ MARKER` and `R4` on. `KNOB 1 LUMA KEY` at 10 o'clock, `SLIDER 4 ROTATE` at 59%. `SLIDER 3 Z` and `SLIDER 6 HUE OFFSET` unchanged.

> **! INPUT LOOKS TOO WIDE**
>
> `MARKER ▶` is on with a 4:3 source. Turn it off.

## Patch: Decaying trails

Luma key with brightness below unity. Each pass is darker, so trails fade out. Reset first (see **Pickup and reset**).

| Input | Output |
|---|---|
| ![Input](guide/img/plain.jpg) | ![Output](guide/img/comet.jpg) |

![Controller settings for Decaying trails](guide/img/controller-16-3.svg)

1. **TURN** `KNOB 1 LUMA KEY` to 10 o'clock.
2. **TURN** `KNOB 5 BRIGHTNESS` to 9 o'clock.

> **★ DECAY TIME**
>
> The closer `KNOB 5 BRIGHTNESS` is to center, the longer the decay. At center, trails don't fade.

**★ TRY IT: Variations**

- [ ] Set the longest decay that still clears completely.
- [ ] Raise `SLIDER 8 DELAY` to break the trail into separate steps.

## Patch: Spiral

Zoom and rotation together, with a slow decay. Reset first (see **Pickup and reset**).

| Input | Output |
|---|---|
| ![Input](guide/img/plain.jpg) | ![Output](guide/img/swirl.jpg) |

![Controller settings for Spiral](guide/img/controller-17-3.svg)

1. **TURN** `KNOB 1 LUMA KEY` to 10 o'clock.
2. **SLIDE** `SLIDER 3 Z` to 25%.
3. **SLIDE** `SLIDER 4 ROTATE` to 67%.
4. **TURN** `KNOB 5 BRIGHTNESS` to 11 o'clock.

> **★ DIRECTION**
>
> `SLIDER 3 Z` above center makes the spiral converge on the middle. `SLIDER 4 ROTATE` below center reverses the rotation.

**★ TRY IT: Variations**

- [ ] Turn on `S4` and set the same rotation again.
- [ ] Offset the center of rotation with `SLIDER 1 X`.

## Patch: Hue-cycling spiral

The spiral without decay, with a hue offset on each pass. Reset first (see **Pickup and reset**).

| Input | Output |
|---|---|
| ![Input](guide/img/plain.jpg) | ![Output](guide/img/rainbow.jpg) |

![Controller settings for Hue-cycling spiral](guide/img/controller-18-3.svg)

1. **TURN** `KNOB 1 LUMA KEY` to 10 o'clock.
2. **SLIDE** `SLIDER 3 Z` to 25%.
3. **SLIDE** `SLIDER 4 ROTATE` to 67%.
4. **SLIDE** `SLIDER 6 HUE OFFSET` to 60%.

> **★ BAND WIDTH**
>
> The further `SLIDER 6 HUE OFFSET` is from center, the narrower the color bands.

**★ TRY IT: Variations**

- [ ] Add `SLIDER 7 HUE LFO` for uneven bands.
- [ ] Raise `SLIDER 5 HUE MOD` to restrict the palette.

## Patch: Four-way mirror

Both mirrors with zoom and hue offset give a pattern that is symmetrical on both axes. Reset first (see **Pickup and reset**).

| Input | Output |
|---|---|
| ![Input](guide/img/plain.jpg) | ![Output](guide/img/butterfly.jpg) |

![Controller settings for Four-way mirror](guide/img/controller-19-3.svg)

1. **TURN** `KNOB 1 LUMA KEY` to 10 o'clock.
2. **TAP** `▶ PLAY` on.
3. **TAP** `● REC` on.
4. **SLIDE** `SLIDER 3 Z` to 25%.
5. **SLIDE** `SLIDER 6 HUE OFFSET` to 60%.

> **★ ADD ROTATION**
>
> The mirror is applied before the rotation, so small `SLIDER 4 ROTATE` changes alter the whole pattern.

**★ TRY IT: Variations**

- [ ] Use one mirror only.
- [ ] Turn on `CYCLE` and move `SLIDER 1 X`.

## Patch: Radial copies

A large rotation step with a slight zoom out places copies in a ring. Reset first (see **Pickup and reset**).

| Input | Output |
|---|---|
| ![Input](guide/img/plain.jpg) | ![Output](guide/img/spinM.jpg) |

![Controller settings for Radial copies](guide/img/controller-20-3.svg)

1. **TURN** `KNOB 1 LUMA KEY` to 10 o'clock.
2. **TAP** `M4` on.
3. **SLIDE** `SLIDER 4 ROTATE` to 79%.
4. **SLIDE** `SLIDER 3 Z` to 79%.
5. **SLIDE** `SLIDER 6 HUE OFFSET` to 58%.

> **★ NUMBER OF COPIES**
>
> Copies per turn is 360° divided by the rotation step. This patch turns about 52° per pass, which gives about 7.

**★ TRY IT: Variations**

- [ ] Set the step to 120° with `R4` for three copies.
- [ ] Set `SLIDER 3 Z` to center for a closed ring.

## Patch: Sharpened edges

Sharpening inside the loop turns hue bands into outlined contours. Reset first (see **Pickup and reset**).

| Input | Output |
|---|---|
| ![Input](guide/img/plain.jpg) | ![Output](guide/img/neon.jpg) |

![Controller settings for Sharpened edges](guide/img/controller-21-3.svg)

1. **TURN** `KNOB 1 LUMA KEY` to 10 o'clock.
2. **SLIDE** `SLIDER 3 Z` to 25%.
3. **SLIDE** `SLIDER 6 HUE OFFSET` to 58%.
4. **TURN** `KNOB 8 SHARPEN` to 11 o'clock.

> **★ NOISE BUILD-UP**
>
> High `KNOB 8 SHARPEN` values amplify noise on each pass. Lower `KNOB 8 SHARPEN` and tap `◀ TRACK` to recover.

**★ TRY IT: Variations**

- [ ] Lower `KNOB 5 BRIGHTNESS` to keep the edges but limit the build-up.
- [ ] Add `KNOB 6 TEMPORAL MIX` to soften the result.

# Part 3: Audio and video reactivity

Modulate any parameter from three audio bands or from input brightness.

## Audio modulation

The audio input is split into three bands. Each has its own amount for all 16 parameters.

| Button | Band | Typical sources |
| --- | --- | --- |
| `◀◀ LOW` | low | kick drum, bass |
| `▶▶ MID` | mid | vocals, guitar, keys |
| `■ HIGH` | high | hi-hats, cymbals, snare noise |

While a band button is lit, knobs and sliders set the **modulation amount** for that band. When it is off they set the parameter again, and the modulation stays active.

### Kick to brightness

![Knobs 1 and 5 and the LOW button](guide/img/controller-23-5.svg)

1. **TURN** `KNOB 1 LUMA KEY` to 10 o'clock.
2. **TURN** `KNOB 5 BRIGHTNESS` to 9 o'clock. This is the base value.
3. **TAP** `◀◀ LOW` on.
4. **TURN** `KNOB 5 BRIGHTNESS` through the center to pick up the amount, then to just before 1 o'clock.
5. **TAP** `◀◀ LOW` off. Play audio with a clear kick drum.

| Between kicks | On the kick |
|---|---|
| ![Between kicks](guide/img/beatoff.jpg) | ![On the kick](guide/img/beaton.jpg) |

> **★ BASE VALUE AND AMOUNT**
>
> Modulation is **added to the current value**, so leave room for the movement. Negative amounts push the other way.

## Combining sources

All three bands can modulate the same parameter. Their contributions are added.

| Low band quiet | Low band to rotate |
|---|---|
| ![Low band quiet](guide/img/spinoff.jpg) | ![Low band to rotate](guide/img/spinon.jpg) |

- **Low to rotate:** `◀◀ LOW` on, `SLIDER 4 ROTATE` slightly above center, `◀◀ LOW` off.
- **High to sharpen:** `■ HIGH` on, `KNOB 8 SHARPEN` slightly up, `■ HIGH` off.
- **Mid to hue offset:** `▶▶ MID` on, `SLIDER 6 HUE OFFSET` slightly above center, `▶▶ MID` off.
- **Low to zoom:** `◀◀ LOW` on, `SLIDER 3 Z` slightly below center, `◀◀ LOW` off.

> **★ BIPOLAR MOVEMENT**
>
> Audio only pushes in one direction. For movement around zero, set the base value slightly negative and the amount positive.

> **! TOO MUCH MODULATION**
>
> Light the band button and return that control to zero: center for bipolar, fully left or down for unipolar. `TRACK ▶` clears all amounts along with everything else.

### Video reactive mode

With `S8` lit, controls set how much **input brightness** modulates each parameter, pixel by pixel. Turn `S8` off to edit the parameters again. The modulation stays active. `SLIDER 8 DELAY` has no video amount.

**★ TRY IT: Exercises**

- [ ] Set a video amount on `SLIDER 4 ROTATE` and move a light through the frame.

# Part 4: Automation

Record control movements as a loop, or generate them with the randomizer.

## Motion looper

The motion looper records all knob and slider movements and plays them back as a loop.

![Button M8 and slider 4](guide/img/controller-26-2.svg)

1. **TAP** `M8` on. Recording starts.
2. **SLIDE** Move one or more controls.
3. **TAP** `M8` off. The loop plays from its start immediately.
4. **LOOK** The recorded movement repeats.

- **Loop length:** The length of the recording, up to **30 seconds**. At 30 seconds, recording stops and the loop starts by itself.
- **Overriding a control:** Move a looping control until it picks up. Its recorded motion is replaced by the new position. Other controls keep looping.
- **Recording again:** A new recording starts from the current values and replaces the **whole** previous loop. There is no overdub.
- **Clearing:** `TRACK ▶` clears the loop and resets all parameters.

> **★ SYNCING TO MUSIC**
>
> There is no tempo sync. Start and stop the recording on the beat to get a loop with the right length.

> **! NOTHING WAS RECORDED**
>
> Movements are only recorded while `S8`, `◀◀ LOW`, `▶▶ MID` and `■ HIGH` are off. The control may also not have reached its pickup point.

**★ TRY IT: Exercises**

- [ ] Record a slow `SLIDER 4 ROTATE` sweep.
- [ ] Record several controls in one pass.

## Randomizer amounts

The randomizer is a step sequencer with random values. It offsets each parameter around its current value, in a pattern that repeats every **8 seconds**.

![LOW and MID lit, with sliders 4 and 6 raised](guide/img/controller-27-2.svg)

1. **TAP** `◀◀ LOW` **and** `▶▶ MID` on. Controls now set the random amount per parameter.
2. **SLIDE** `SLIDER 4 ROTATE` through the center, then away from it. Distance from center sets the amount.
3. **SLIDE** Repeat for `SLIDER 6 HUE OFFSET` or any other control.
4. **TAP** `◀◀ LOW` and `▶▶ MID` off. The controls set parameters again.

| 0 s | 1 s | 2 s | 3 s |
|---|---|---|---|
| ![0 s](guide/img/rnd1.jpg) | ![1 s](guide/img/rnd2.jpg) | ![2 s](guide/img/rnd3.jpg) | ![3 s](guide/img/rnd4.jpg) |

> **★ THE KNOB STILL SETS THE BASE VALUE**
>
> Random values are chosen around the current knob or loop value, and stay within the control's range. Range buttons also scale the random amount.

### Turning it off

**One parameter:** light `◀◀ LOW` and `▶▶ MID` and return its control to zero (center for bipolar, fully left or down for unipolar). **All parameters:** use the pattern knob (see **Randomizer settings**), or `TRACK ▶`, which also resets everything else.

## Randomizer settings

With `▶▶ MID` and `■ HIGH` lit, three knobs set the randomizer. Other controls have no effect in this mode.

![MID and HIGH lit, with knobs 1, 2 and 8 marked](guide/img/controller-28-2.svg)

| Knob | Setting | Fully left | Fully right | Default |
| --- | --- | --- | --- | --- |
| A `KNOB 1 LUMA KEY` | steps per 8 seconds: 4, 8, 16 or 32 | 4 | 32 | 16 |
| B `KNOB 2 MIX` | glide between steps | instant | continuous | instant |
| C `KNOB 8 SHARPEN` | pattern | **off** | pattern 127 | pattern 1 |

> **★ OFF SWITCH AND RECALL**
>
> `KNOB 8 SHARPEN` fully left turns the randomizer off and keeps the amounts. A given `KNOB 8 SHARPEN` position always gives the same pattern, so patterns can be recalled.

> **! A SETTING DOESN'T CHANGE**
>
> Pickup applies here too. Sweep the knob from fully left to fully right.

### Layering

All sources can act on the same parameter. They are applied in this order:

| Order | Source | Effect |
| --- | --- | --- |
| 1 | knob or motion loop | sets the base value |
| 2 | randomizer | picks a value around the base |
| 3 | audio bands and input brightness | add modulation on top |

**★ TRY IT: Exercise**

- [ ] Load a patch from Part 2, loop `SLIDER 3 Z`, randomize `SLIDER 6 HUE OFFSET`, and assign the low band to `SLIDER 4 ROTATE`.

## Troubleshooting

| Symptom | Cause and fix |
| --- | --- |
| Unknown state | Do a **full reset**: all buttons off, `TRACK ▶` on and off, then `◀ TRACK`. |
| One control has no effect | It hasn't reached its pickup point. Sweep the full range. |
| No control changes the picture | `◀◀ LOW`, `▶▶ MID`, `■ HIGH` or `S8` is lit, so controls are setting amounts. If they are off, check the controller's USB cable and restart the app. |
| Only the input is visible | Raise `KNOB 1 LUMA KEY` or turn `KNOB 2 MIX` right. The luma key needs dark areas in the input. |
| Output frozen or a solid color | Lower `KNOB 1 LUMA KEY`, then tap `◀ TRACK`. |
| Output too bright | Lower `KNOB 5 BRIGHTNESS` and `KNOB 8 SHARPEN`. |
| Output is black | Check the video source. Return `KNOB 2 MIX` to center. Turn off `MARKER SET`. |
| Wrong camera, or color bars | Switch the video source, see **Setup**. Color bars usually mean the capture stick has no HDMI signal. |
| Strobing | `KNOB 2 MIX` or `KNOB 6 TEMPORAL MIX` is negative. Return it to center or slightly right. |
| Parameters move by themselves | A motion loop, the randomizer or audio modulation is active. `TRACK ▶` stops all three. |
| No response to audio | Check the input level and the audio input (see **Setup**), and that an amount is set. If `)` was pressed on a keyboard, restart the app. |
| `◀ TRACK` doesn't work | Move any other control, then tap until the button lights. |
| Movement is too coarse | A range button is lit. R is ×10. |
| Ranges too wide with no range button lit | Feedforward (`R8`) was used. Restart the app. |
| Low frame rate, or a lightning bolt on screen | The Pi is short of power. See **Setup**. |

## Setup

| Topic | Details |
| --- | --- |
| Hardware | Raspberry Pi 3B, USB camera or USB video capture device, Korg nanoKONTROL2, HDMI display. Connect everything before power. |
| Video source | At startup the app opens a capture device if there is one, otherwise a webcam, in any USB port. To switch to the next source, press `8` on a keyboard, or light `◀◀ LOW` and `■ HIGH` and tap `◀ TRACK`. This also finds video and audio devices plugged in later. A new microphone can take up to 10 seconds to respond. |
| Power | Use a 5.1 V, 2.5 A supply. Undervoltage halves the processor speed. `vcgencmd get_throttled` prints `throttled=0x0` if there has been none since boot. |
| MIDI | Knobs send CC 16–23 and **sliders CC 120–127**. Buttons use Korg's default CC numbers in **toggle** mode (127, then 0). Configure this in Korg Kontrol Editor. The app opens the first MIDI device found at startup. |
| Audio input | Chosen at startup, and again when you switch the video source: a USB sound card or microphone if there is one, otherwise a webcam's microphone, otherwise the sound of the capture device. A webcam can supply only the sound while the picture comes from HDMI. The app has no audio output. |
| Start and stop | If the Pi is configured to start `pi/switch_apps.py`, the app runs at boot. Light `◀◀ LOW`, `▶▶ MID`, `■ HIGH`, `▶ PLAY` and `● REC` together to stop it and open the **app menu**: `◀ TRACK` and `TRACK ▶` move, `CYCLE` selects. Select auto waaave to restart it, another VSERPI app, reboot or shut down. Then turn the five buttons off. Esc on a keyboard also opens the menu. |
| Storage | Settings, amounts and loops are not saved. They are lost when the app closes. |
| Processing | 640x480 internally, 720x480 output, 30 fps. |
| Known issues | The `▶▶ MID` amount on `SLIDER 1 X` follows the low band. Feedforward's wider ranges persist until a restart. Each MARKER button switches two functions. |

auto_waaave was created by [Andrei Jay](https://andreijaycreativecoding.com/AUTO-WAAAVE-MANUAL). This fork adds the randomizer, reworks the motion looper and pickup, and renders faster.

## Keyboard and code settings

### Keyboard

Keys offset the parameters, on top of the knobs. Steps are small, so hold the key down. `!` resets the keyboard offsets (except `;` and `'`) and clears the delay line.

| Keys | Parameter | Keys | Parameter |
| --- | --- | --- | --- |
| `k` `,` | luma key | `s` `x` | X displace |
| `j` `m` | mix | `d` `c` | Y displace |
| `f` `v` | hue | `a` `z` | Z displace |
| `g` `b` | saturation | `q` `w` | rotate |
| `h` `n` | brightness | `e` `r` | hue mod |
| `o` `p` | temporal mix | `t` `y` | hue offset |
| `;` `'` | temporal resonance | `u` `i` | hue LFO |
| `l` `.` | sharpen | `[` `]` | delay |
| `1` | clear the delay line | `5` `6` | vertical, horizontal mirror |
| `2` `3` `4` | brightness, hue, saturation invert | `7` | toroidal wrap |
| `8` | next video source, and look for audio inputs again |  |  |

> **! AVOID THE ) KEY**
>
> It normalizes audio levels to 0 to 1, but the app still divides them by 200. Audio modulation drops to almost nothing until the app is restarted.

### Compile-time settings

Edit these in `AUTO_WAAAVE_4_5/src`, then run `make` on the Pi. They are untested on the Pi in this version, so keep a copy of the working build.

| Setting | Where | Effect |
| --- | --- | --- |
| Delay length | `framebufferLength` in `ofApp.cpp` | Number of stored frames, 30 per second. Longer delays use more GPU memory, so lower the resolution first. |
| Internal resolution | `scaleswitch=0`, `width=320` **and** `height=240` in `ofApp.cpp` | Leaves memory for `framebufferLength=120`, a 4-second delay. Change all three, or the input only fills a quarter of the frame. HD aspect no longer works. |
| Output size | `settings.setSize` in `main.cpp` | Should match the Pi's HDMI mode. Internal resolution stays at 640x480, so a larger output adds no detail. |

## Knobs and sliders

| Control | Parameter | CC | Zero | Range | S, M, R |
| --- | --- | --- | --- | --- | --- |
| `KNOB 1 LUMA KEY` | Luma key threshold | 16 | left | 0 to 1 |  |
| `KNOB 2 MIX` | Mix | 17 | center | -2 to 2 |  |
| `KNOB 3 HUE` | Hue multiplier | 18 | center | 0.75 to 1.25 |  |
| `KNOB 4 SATURATION` | Saturation multiplier | 19 | center | 0.8 to 1.2 |  |
| `KNOB 5 BRIGHTNESS` | Brightness multiplier | 20 | center | 0.8 to 1.2 |  |
| `KNOB 6 TEMPORAL MIX` | Temporal filter mix | 21 | center | -1.1 to 1.1 |  |
| `KNOB 7 TEMPORAL RES` | Temporal filter resonance | 22 | left | 0 to 1 |  |
| `KNOB 8 SHARPEN` | Sharpen | 23 | left | 0 to 0.5 |  |
| `SLIDER 1 X` | X displace | 120 | center | ±1% of width | ×2, ×5, ×10 |
| `SLIDER 2 Y` | Y displace | 121 | center | ±1% of height | ×2, ×5, ×10 |
| `SLIDER 3 Z` | Z displace (zoom) | 122 | center | 0.95 to 1.05 | ×2, ×5, ×10 |
| `SLIDER 4 ROTATE` | Rotate | 123 | center | ±18° | ×2, ×5, ×10 |
| `SLIDER 5 HUE MOD` | Hue mod | 124 | down | 0 to 4 | ×½, ×⅓, ×¼ |
| `SLIDER 6 HUE OFFSET` | Hue offset | 125 | center | ±0.25 (90°) | ×2, ×4, ×8 |
| `SLIDER 7 HUE LFO` | Hue LFO | 126 | center | ±0.25 | ×2, ×4, ×8 |
| `SLIDER 8 DELAY` | Delay | 127 | down | 0 to 59 frames |  |

Ranges are for feedback mode. The S, M and R buttons next to sliders 1 to 7 send CC 32–38, 48–54 and 64–70.

### Knob positions

| O'clock | 9 | 10 | 11 | 12 | 1 | 2 | 3 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| MIDI value | 21 | 35 | 49 | 64 | 78 | 92 | 106 |

## Buttons

![The mode buttons are lit](guide/img/controller-33-1.svg)

| Button | Function | CC |
| --- | --- | --- |
| `◀◀ LOW` | controls set low band amounts | 43 |
| `▶▶ MID` | controls set mid band amounts | 44 |
| `■ HIGH` | controls set high band amounts | 42 |
| `◀◀ LOW` + `▶▶ MID` | controls set **randomizer** amounts | 43, 44 |
| `▶▶ MID` + `■ HIGH` | **randomizer** settings: `KNOB 1 LUMA KEY` steps, `KNOB 2 MIX` glide, `KNOB 8 SHARPEN` pattern or off | 44, 42 |
| `◀◀ LOW` + `■ HIGH` | no amounts of its own: the last one lit applies. `◀ TRACK` also switches to the next video source and looks for audio inputs again | 43, 42 |
| `◀◀ LOW` + `▶▶ MID` + `■ HIGH` + `▶ PLAY` + `● REC` | stop the app and open the **app menu**, if the Pi has it. See **Setup** | 43, 44, 42, 41, 45 |
| `S8` | controls set video reactive amounts | 39 |
| `M8` | **motion looper**: on records, off plays | 55 |
| `R8` | feedforward | 71 |
| `▶ PLAY` | horizontal mirror | 41 |
| `● REC` | vertical mirror | 45 |
| `CYCLE` | toroidal wrap | 46 |
| `MARKER SET` | brightness invert **and** luma key invert | 60 |
| `◀ MARKER` | saturation invert **and** mirror wrap | 61 |
| `MARKER ▶` | hue invert **and** HD aspect | 62 |
| `◀ TRACK` | clear the delay line | 58 |
| `TRACK ▶` | reset parameters, amounts, loop and randomizer. Toggles are unchanged | 59 |
