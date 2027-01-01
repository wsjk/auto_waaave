"""The text of the guide. Run make_guide.py after a change.

In text, {K1} is a knob, {F1} a slider and {M8}, {LOW}... a button. **bold** and `code` also work.
Use the real parameter names and plain technical language.
Every patch was rendered with the real app: "at" holds the MIDI values that made its picture.
"""

TITLE = "auto waaave"
SUBTITLE = "User guide: video feedback, audio reactivity, motion looper and randomizer"

KNOBS = {
    "K1": {"short": "LUMA KEY", "two_way": False},
    "K2": {"short": "MIX", "two_way": True},
    "K3": {"short": "HUE", "two_way": True},
    "K4": {"short": "SATURATION", "two_way": True},
    "K5": {"short": "BRIGHTNESS", "two_way": True},
    "K6": {"short": "TEMPORAL MIX", "two_way": True},
    "K7": {"short": "TEMPORAL RES", "two_way": False},
    "K8": {"short": "SHARPEN", "two_way": False},
}
SLIDERS = {
    "F1": {"short": "X", "two_way": True},
    "F2": {"short": "Y", "two_way": True},
    "F3": {"short": "Z", "two_way": True},
    "F4": {"short": "ROTATE", "two_way": True},
    "F5": {"short": "HUE MOD", "two_way": False},
    "F6": {"short": "HUE OFFSET", "two_way": True},
    "F7": {"short": "HUE LFO", "two_way": True},
    "F8": {"short": "DELAY", "two_way": False},
}
BUTTONS = {
    "LOW": "◀◀ LOW", "MID": "▶▶ MID", "HIGH": "■ HIGH", "PLAY": "▶ PLAY", "REC": "● REC",
    "WRAP": "CYCLE", "CLEAR": "◀ TRACK", "RESET": "TRACK ▶",
    "SET": "MARKER SET", "MARKL": "◀ MARKER", "MARKR": "MARKER ▶",
}

PARTS = {
    "start": {"label": "START", "name": "About this guide", "colour": "#22222c"},
    "1": {"label": "PART 1", "name": "Basics", "colour": "#2f7bff"},
    "2": {"label": "PART 2", "name": "Feedback controls", "colour": "#f2620f"},
    "3": {"label": "PART 3", "name": "Audio and video reactivity", "colour": "#a53df5"},
    "4": {"label": "PART 4", "name": "Automation", "colour": "#12a05b"},
    "help": {"label": "REFERENCE", "name": "Troubleshooting and tables", "colour": "#f0305f"},
}


def patch(title, line, picture, steps, at, lit=(), tip=None, more=None):
    marks = [(n, control, kind) for n, (kind, control, _) in enumerate(steps, 1)]
    return {"part": "2", "title": f"Patch: {title}", "blocks": [
        ("p", line + " Reset first (see **Pickup and reset**)."),
        ("pictures", [("plain", "Input"), (picture, "Output")]),
        ("controller", {"marks": marks, "lit": lit, "at": at}, f"Controller settings for {title}"),
        ("steps", [(kind, text) for kind, _, text in steps]),
        ("tip",) + tip,
        ("try", "Variations", more),
    ]}


KEY10 = ("TURN", "K1", "{K1} to 10 o'clock.")

PAGES = [
    {"part": "start", "title": "About this guide", "blocks": [
        ("p", "Controls are shown on a drawing of the nanoKONTROL2. **Numbered dots** match the numbered steps. Yellow knobs and sliders show the position to set."),
        ("h", "Actions"),
        ("steps", [
            ("TAP", "Press and release a button. Buttons are toggles: lit is on."),
            ("TURN", "Turn a knob."),
            ("SLIDE", "Move a slider."),
            ("LOOK", "Check the output."),
        ]),
        ("h", "Notation"),
        ("table", ["Notation", "Meaning"], [
            ["{K1}", "knob 1, counted from the left, and its parameter"],
            ["{F3}", "slider 3, counted from the left, and its parameter"],
            ["{M8}", "the M button next to slider 8. S, M and R are the solo, mute and record buttons"],
            ["{LOW}", "a transport button and its function"],
            ["10 o'clock", "knob pointer position. 12 o'clock is the center"],
        ]),
        ("oops", "PHOTOSENSITIVITY WARNING", "Some settings strobe at up to 30 frames per second, which can trigger seizures in people with photosensitive epilepsy. Warn your audience, and stop if anyone feels unwell."),
    ]},

    # ---- part 1 -------------------------------------------------------------
    {"part": "1", "title": "Basics", "intro": "Signal flow, controller layout, startup, and how knobs pick up stored values.",
     "will": ["Signal flow", "Controller layout", "Startup and first patch", "Pickup and reset"]},

    {"part": "1", "title": "Signal flow", "blocks": [
        ("p", "auto waaave is a video feedback processor. It keeps the last 60 output frames in a **delay line**. For each new frame, it reads one stored frame, transforms it, and combines it with the live input. The result goes to the screen and back into the delay line, 30 times a second."),
        ("pictures", [("plain", "Input"), ("trails", "Feedback, no transform"), ("rainbow", "Feedback with Z, rotate and hue offset")]),
        ("h", "Order of processing"),
        ("table", ["Stage", "Controls"], [
            ["1. Read a stored frame", "{F8}"],
            ["2. Transform its coordinates", "{F1} {F2} {F3} {F4}, mirrors and wrap"],
            ["3. Change its color", "{K3} {K4} {K5} {F5} {F6} {F7}, inverts"],
            ["4. Combine it with the input", "{K2}, then {K1}"],
            ["5. Blend in the previous output frame", "{K6} {K7}"],
            ["6. Sharpen, display and store", "{K8}"],
        ]),
        ("tip", "CHANGES ACCUMULATE", "Each transform is applied again on every pass through the loop. A 1% zoom per pass doubles the size in about 70 passes. Small settings are usually enough."),
    ]},

    {"part": "1", "title": "Controller layout", "blocks": [
        ("p", "The app is controlled by a Korg **nanoKONTROL2**, which has 8 knobs, 8 sliders and three buttons per channel, plus transport buttons. Channels are numbered 1 to 8 from the left."),
        ("controller", {"labels": True}, "The nanoKONTROL2 with its eight channels numbered"),
        ("table", ["Knob", "Effect on the feedback", "Slider", "Effect on the feedback"], [
            ["{K1}", "keys it into dark parts of the input", "{F1}", "horizontal displacement"],
            ["{K2}", "crossfades input and feedback", "{F2}", "vertical displacement"],
            ["{K3}", "hue multiplier", "{F3}", "zoom"],
            ["{K4}", "saturation multiplier", "{F4}", "rotation"],
            ["{K5}", "brightness multiplier", "{F5}", "limits the hue range"],
            ["{K6}", "blends in the previous output frame", "{F6}", "adds a constant to hue"],
            ["{K7}", "saturation and brightness boost of that frame", "{F7}", "hue shift that depends on hue"],
            ["{K8}", "sharpens the output", "{F8}", "delay time"],
        ]),
        ("cards", [
            ("Unipolar controls", "{K1} {K7} {K8} {F5} {F8} run from 0 to maximum. Zero is fully left or down."),
            ("Bipolar controls", "All others run from negative to positive. Zero is at the center."),
        ]),
    ]},

    {"part": "1", "title": "Startup and first patch", "blocks": [
        ("steps", [
            ("DO", "Connect the display, video input and controller."),
            ("DO", "Connect power last. The MIDI controller is only detected at startup."),
            ("LOOK", "After a minute or two the app starts and shows the input."),
            ("TAP", "Turn off any lit buttons."),
        ]),
        ("h", "Basic luma key feedback"),
        ("controller", {"marks": [(1, "K1", "TURN"), (3, "CLEAR", "TAP")], "at": {"K1": 35}}, "Knob 1 at 10 o'clock"),
        ("steps", [
            ("TURN", "{K1} fully left, then to 10 o'clock."),
            ("LOOK", "Move a bright object against a dark background. It leaves trails."),
            ("TAP", "{CLEAR} clears the delay line."),
        ]),
        ("pictures", [("plain", "{K1} fully left"), ("trails", "{K1} at 10 o'clock")]),
        ("tip", "HOW THE KEY WORKS", "Input pixels darker than the {K1} threshold are replaced with feedback. Brighter pixels show the input. High-contrast input works best."),
        ("oops", "OUTPUT FROZEN", "The threshold is above the brightness of the whole input, so only feedback is shown. Turn {K1} left."),
    ]},

    {"part": "1", "title": "Pickup and reset", "blocks": [
        ("p", "Every parameter has a stored value, which can differ from the physical knob position after a startup, a reset or a mode change. To avoid jumps, a control has **no effect until it reaches or passes the stored value**. This is called pickup."),
        ("cards", [
            ("Unipolar, after a reset", "The stored value is 0. Turn fully left (or down), then up."),
            ("Bipolar, after a reset", "The stored value is 0. Move through the center."),
        ]),
        ("p", "If you don't know the stored value, sweep the control across its whole range."),
        ("h", "Full reset"),
        ("controller", {"marks": [(2, "RESET", "TAP"), (4, "CLEAR", "TAP")], "lit": ["RESET"]}, "The two TRACK buttons"),
        ("steps", [
            ("TAP", "Turn off all lit buttons."),
            ("TAP", "{RESET} on. All parameters, audio and video amounts, the motion loop and the randomizer are reset."),
            ("TAP", "{RESET} off."),
            ("TAP", "{CLEAR} clears the delay line."),
        ]),
        ("oops", "RESET AND CLEAR TRIGGER WHEN TURNED ON", "If the button is already lit, tap it twice. {CLEAR} also needs a message from another control before it works a second time."),
        ("tip", "WHAT RESET DOESN'T CHANGE", "Reset leaves the toggles (range, mirror, wrap, invert) as they are. Turn those off by hand."),
    ]},

    # ---- part 2 -------------------------------------------------------------
    {"part": "2", "title": "Feedback controls", "intro": "Geometry, color, mix, temporal filter, delay and edge modes, followed by six example patches.",
     "will": ["Displacement, zoom and rotation", "Color", "Mix and temporal filter", "Delay and feedforward", "Mirrors, wrap and inverts", "Six patches"]},

    {"part": "2", "title": "Geometry", "blocks": [
        ("p", "Set up a luma key first ({K1} at 10 o'clock), then move one slider slightly off center."),
        ("cards", [
            ("{F3}", "Zoom. Below center the feedback expands, above center it shrinks. 0.95 to 1.05 per pass."),
            ("{F4}", "Rotation around the center of the frame. ±18° per pass."),
            ("{F1}", "Horizontal displacement. ±1% of the width per pass."),
            ("{F2}", "Vertical displacement. ±1% of the height per pass."),
        ]),
        ("h", "Range buttons"),
        ("p", "The S, M and R buttons multiply the range of sliders 1 to 4."),
        ("controller", {"marks": [(1, "F4", "SLIDE"), (2, "S4", "TAP"), (3, "M4", "TAP"), (4, "R4", "TAP")], "at": {"F4": 100}}, "Slider 4 and its S, M and R buttons"),
        ("pictures", [("spin0", "none: ×1"), ("spinS", "S: ×2"), ("spinM", "M: ×5"), ("spinR", "R: ×10")]),
        ("oops", "RANGE BUTTONS APPLY ON THE NEXT SLIDER MOVE", "Move the slider after changing its range. If more than one is lit, the largest range is used."),
        ("try", "Exercises", ["Build a zoom tunnel with {F3} alone.", "Compare {F4} at the same position with S, M and R."]),
    ]},

    {"part": "2", "title": "Color", "blocks": [
        ("p", "Color controls act on the feedback in HSB. They are easiest to see with some {F3} or {F4}, which separates the passes."),
        ("cards", [
            ("{F6}", "Adds a constant to hue on each pass. Produces full-spectrum cycling."),
            ("{F7}", "Adds a hue shift that depends on the current hue, so colors cycle unevenly."),
            ("{F5}", "Wraps hue at a lower maximum, which limits the palette. Has most effect together with {F6}."),
            ("{K3}", "Hue multiplier, 0.75 to 1.25."),
            ("{K4}", "Saturation multiplier, 0.8 to 1.2."),
            ("{K5}", "Brightness multiplier, 0.8 to 1.2. Below center, trails decay. Above center, they build up to full brightness."),
            ("{K8}", "Sharpens the output before it is stored, so edges are enhanced again on each pass."),
            ("Range buttons", "Sliders 6 and 7: S ×2, M ×4, R ×8."),
        ]),
        ("pictures", [("rainbow", "{F6}"), ("gold", "{F6} and {F5}"), ("neon", "{F6} and {K8}")]),
        ("tip", "HUE MOD RANGE IS INVERTED", "{F5} has its widest range with no button lit. S, M and R reduce it to ½, ⅓ and ¼."),
        ("p", "{SET}, {MARKL} and {MARKR} invert brightness, saturation and hue. See **Combined toggles**."),
    ]},

    {"part": "2", "title": "Mix", "blocks": [
        ("p", "{K2} crossfades the whole frame between input and feedback, regardless of brightness. The luma key is applied after it."),
        ("controller", {"marks": [(1, "K2", "TURN")], "at": {"K2": 92}}, "Knob 2 at 2 o'clock"),
        ("steps", [
            ("TURN", "{K2} through the center to pick it up."),
            ("TURN", "Right, to 2 o'clock: 90% feedback, 10% input. Long, translucent trails."),
            ("TURN", "Left, to 10 o'clock: negative mix. Feedback is **subtracted**, which gives alternating stripes and strobing."),
        ]),
        ("pictures", [("mixblend", "{K2} at 2 o'clock"), ("mixstripes", "{K2} at 10 o'clock")]),
        ("table", ["Position", "Mix", "Result"], [
            ["fully left", "-2", "strong subtraction, strobing"],
            ["12 o'clock", "0", "input only"],
            ["1 o'clock", "0.5", "equal parts"],
            ["just past 2 o'clock", "1", "feedback only"],
            ["fully right", "2", "input is subtracted, output goes to black"],
        ]),
        ("oops", "BLACK OUTPUT OR STROBING", "Black: {K2} is past the feedback-only point, so turn it back to 2 o'clock. Strobing: both {K2} and {K6} strobe when they are negative."),
    ]},

    {"part": "2", "title": "Temporal filter", "blocks": [
        ("p", "The temporal filter blends the previous output frame into the current one. That frame is not transformed, and {F8} has no effect on it."),
        ("cards", [
            ("{K6}", "Amount, -1.1 to 1.1. Positive values blur motion. Negative values give stripes and strobing."),
            ("{K7}", "Resonance: raises the saturation and brightness of the previous frame. No effect while {K6} is 0."),
        ]),
        ("h", "With hue cycling"),
        ("controller", {"marks": [(1, "K1", "TURN"), (2, "F3", "SLIDE"), (3, "F6", "SLIDE"), (4, "K7", "TURN"), (5, "K6", "TURN")], "at": {"K1": 35, "F3": 30, "F6": 78, "K7": 64, "K6": 92}}, "Temporal filter with hue cycling"),
        ("steps", [
            ("TURN", "{K1} to 10 o'clock."),
            ("SLIDE", "{F3} to 25%."),
            ("SLIDE", "{F6} to 60%."),
            ("TURN", "{K7} to 12 o'clock."),
            ("TURN", "{K6} to 2 o'clock for smooth gradients, or 9 o'clock for stripes."),
        ]),
        ("pictures", [("smearlong", "{K6} only"), ("smearboost", "{K6} and {K7}"), ("smearcloud", "positive, hue cycling"), ("smearzebra", "negative, hue cycling")]),
    ]},

    {"part": "2", "title": "Delay and feedforward", "blocks": [
        ("p", "{F8} sets which stored frame is read, from the previous frame up to 60 frames (**2 seconds**) back."),
        ("pictures", [("trails", "{F8} at 0: continuous trail"), ("clones", "{F8} at 70%: separate copies"), ("ghostdelay", "Feedforward: single echo")]),
        ("controller", {"marks": [(1, "K1", "TURN"), (2, "F8", "SLIDE"), (3, "R8", "TAP")], "at": {"K1": 35, "F8": 90}}, "Knob 1, slider 8 and button R8"),
        ("steps", [
            ("TURN", "{K1} to 10 o'clock."),
            ("SLIDE", "{F8} to 70%. Moving objects repeat at that interval."),
            ("TAP", "{R8} switches to feedforward. Tap again for feedback."),
        ]),
        ("h", "Feedforward"),
        ("p", "With {R8} lit, the delay line stores the **input** and not the output. Nothing recirculates, so you get one delayed copy. Try {K2} at 1 o'clock."),
        ("oops", "FEEDFORWARD WIDENS THE RANGES", "It raises hue, saturation and brightness to 0 to 2, and X, Y and Z to ten times their range. These stay in effect after {R8} is turned off, until the app is restarted."),
    ]},

    {"part": "2", "title": "Mirrors and wrap", "blocks": [
        ("p", "These toggles change how the feedback is read across the frame and beyond its edges. With no wrap mode on, anything outside the frame is black."),
        ("controller", {"marks": [(1, "PLAY", "TAP"), (2, "REC", "TAP"), (3, "WRAP", "TAP"), (4, "MARKL", "TAP")]}, "The mirror and wrap buttons"),
        ("steps", [
            ("TAP", "{PLAY}: horizontal mirror. The left and right halves match."),
            ("TAP", "{REC}: vertical mirror. The top and bottom halves match."),
            ("TAP", "{WRAP}: toroidal wrap. Content that leaves one edge enters at the opposite one."),
            ("TAP", "{MARKL}: mirror wrap. Content reflects at the edges. Also inverts saturation."),
        ]),
        ("pictures", [("butterfly", "Horizontal and vertical mirror"), ("wrapslide", "Toroidal wrap with X and Y displacement")]),
        ("tip", "PLAY AND REC ARE NOT TRANSPORT CONTROLS", "They are the mirror toggles. Motion recording is on {M8}. See **Motion looper**."),
        ("oops", "MIRROR WRAP HAS NO EFFECT", "Toroidal wrap takes priority, so turn {WRAP} off. Wrapping only shows when content crosses an edge."),
        ("try", "Exercises", ["Compare toroidal and mirror wrap with the same {F1} setting."]),
    ]},

    {"part": "2", "title": "Combined toggles", "blocks": [
        ("p", "Each MARKER button switches **two functions at once**. They can't be separated without changing the code."),
        ("controller", {"marks": [("A", "SET", "TAP"), ("B", "MARKL", "TAP"), ("C", "MARKR", "TAP")]}, "The three MARKER buttons"),
        ("table", ["Button", "Inverts", "Second function"], [
            ["A {SET}", "brightness", "**luma key invert**: {K1} keys feedback into bright areas. Turning it right keys **less**"],
            ["B {MARKL}", "saturation", "**mirror wrap** at the frame edges"],
            ["C {MARKR}", "hue", "**HD aspect**: scales the input to 16:9 and crops the right side. For widescreen sources that look squeezed"],
        ]),
        ("pictures", [("brightkey", "{SET}: feedback inside bright areas"), ("edges", "{MARKL}: mirror wrap fills the frame"), ("crop", "{MARKR}: 4:3 input stretched and cropped")]),
        ("h", "Settings for the first two pictures"),
        ("steps", [
            ("TAP", "{SET} on. {K1} at 12 o'clock, {F3} at 25%, {F6} at 58%."),
            ("TAP", "{SET} off, {MARKL} and {R4} on. {K1} at 10 o'clock, {F4} at 59%. {F3} and {F6} unchanged."),
        ]),
        ("oops", "INPUT LOOKS TOO WIDE", "{MARKR} is on with a 4:3 source. Turn it off."),
    ]},

    patch("Decaying trails", "Luma key with brightness below unity. Each pass is darker, so trails fade out.", "comet",
          [KEY10, ("TURN", "K5", "{K5} to 9 o'clock.")], {"K1": 35, "K5": 21},
          tip=("DECAY TIME", "The closer {K5} is to center, the longer the decay. At center, trails don't fade."),
          more=["Set the longest decay that still clears completely.", "Raise {F8} to break the trail into separate steps."]),
    patch("Spiral", "Zoom and rotation together, with a slow decay.", "swirl",
          [KEY10, ("SLIDE", "F3", "{F3} to 25%."), ("SLIDE", "F4", "{F4} to 67%."), ("TURN", "K5", "{K5} to 11 o'clock.")],
          {"K1": 35, "F3": 30, "F4": 85, "K5": 49},
          tip=("DIRECTION", "{F3} above center makes the spiral converge on the middle. {F4} below center reverses the rotation."),
          more=["Turn on {S4} and set the same rotation again.", "Offset the center of rotation with {F1}."]),
    patch("Hue-cycling spiral", "The spiral without decay, with a hue offset on each pass.", "rainbow",
          [KEY10, ("SLIDE", "F3", "{F3} to 25%."), ("SLIDE", "F4", "{F4} to 67%."), ("SLIDE", "F6", "{F6} to 60%.")],
          {"K1": 35, "F3": 30, "F4": 85, "F6": 78},
          tip=("BAND WIDTH", "The further {F6} is from center, the narrower the color bands."),
          more=["Add {F7} for uneven bands.", "Raise {F5} to restrict the palette."]),
    patch("Four-way mirror", "Both mirrors with zoom and hue offset give a pattern that is symmetrical on both axes.", "butterfly",
          [KEY10, ("TAP", "PLAY", "{PLAY} on."), ("TAP", "REC", "{REC} on."), ("SLIDE", "F3", "{F3} to 25%."), ("SLIDE", "F6", "{F6} to 60%.")],
          {"K1": 35, "F3": 30, "F6": 78}, lit=["PLAY", "REC"],
          tip=("ADD ROTATION", "The mirror is applied before the rotation, so small {F4} changes alter the whole pattern."),
          more=["Use one mirror only.", "Turn on {WRAP} and move {F1}."]),
    patch("Radial copies", "A large rotation step with a slight zoom out places copies in a ring.", "spinM",
          [KEY10, ("TAP", "M4", "{M4} on."), ("SLIDE", "F4", "{F4} to 79%."), ("SLIDE", "F3", "{F3} to 79%."), ("SLIDE", "F6", "{F6} to 58%.")],
          {"K1": 35, "F3": 100, "F4": 100, "F6": 74}, lit=["M4"],
          tip=("NUMBER OF COPIES", "Copies per turn is 360° divided by the rotation step. This patch turns about 52° per pass, which gives about 7."),
          more=["Set the step to 120° with {R4} for three copies.", "Set {F3} to center for a closed ring."]),
    patch("Sharpened edges", "Sharpening inside the loop turns hue bands into outlined contours.", "neon",
          [KEY10, ("SLIDE", "F3", "{F3} to 25%."), ("SLIDE", "F6", "{F6} to 58%."), ("TURN", "K8", "{K8} to 11 o'clock.")],
          {"K1": 35, "F3": 30, "F6": 74, "K8": 49},
          tip=("NOISE BUILD-UP", "High {K8} values amplify noise on each pass. Lower {K8} and tap {CLEAR} to recover."),
          more=["Lower {K5} to keep the edges but limit the build-up.", "Add {K6} to soften the result."]),

    # ---- part 3 -------------------------------------------------------------
    {"part": "3", "title": "Audio and video reactivity", "intro": "Modulate any parameter from three audio bands or from input brightness.",
     "will": ["Frequency bands and amounts", "A kick-driven patch", "Combining bands", "Video reactive mode"]},

    {"part": "3", "title": "Audio modulation", "blocks": [
        ("p", "The audio input is split into three bands. Each has its own amount for all 16 parameters."),
        ("table", ["Button", "Band", "Typical sources"], [
            ["{LOW}", "low", "kick drum, bass"],
            ["{MID}", "mid", "vocals, guitar, keys"],
            ["{HIGH}", "high", "hi-hats, cymbals, snare noise"],
        ]),
        ("p", "While a band button is lit, knobs and sliders set the **modulation amount** for that band. When it is off they set the parameter again, and the modulation stays active."),
        ("h", "Kick to brightness"),
        ("controller", {"marks": [(1, "K1", "TURN"), (2, "K5", "TURN"), (3, "LOW", "TAP")], "lit": ["LOW"], "at": {"K1": 35, "K5": 21}}, "Knobs 1 and 5 and the LOW button"),
        ("steps", [
            ("TURN", "{K1} to 10 o'clock."),
            ("TURN", "{K5} to 9 o'clock. This is the base value."),
            ("TAP", "{LOW} on."),
            ("TURN", "{K5} through the center to pick up the amount, then to just before 1 o'clock."),
            ("TAP", "{LOW} off. Play audio with a clear kick drum."),
        ]),
        ("pictures", [("beatoff", "Between kicks"), ("beaton", "On the kick")]),
        ("tip", "BASE VALUE AND AMOUNT", "Modulation is **added to the current value**, so leave room for the movement. Negative amounts push the other way."),
    ]},

    {"part": "3", "title": "Combining sources", "blocks": [
        ("p", "All three bands can modulate the same parameter. Their contributions are added."),
        ("pictures", [("spinoff", "Low band quiet"), ("spinon", "Low band to rotate")]),
        ("cards", [
            ("Low to rotate", "{LOW} on, {F4} slightly above center, {LOW} off."),
            ("High to sharpen", "{HIGH} on, {K8} slightly up, {HIGH} off."),
            ("Mid to hue offset", "{MID} on, {F6} slightly above center, {MID} off."),
            ("Low to zoom", "{LOW} on, {F3} slightly below center, {LOW} off."),
        ]),
        ("tip", "BIPOLAR MOVEMENT", "Audio only pushes in one direction. For movement around zero, set the base value slightly negative and the amount positive."),
        ("oops", "TOO MUCH MODULATION", "Light the band button and return that control to zero: center for bipolar, fully left or down for unipolar. {RESET} clears all amounts along with everything else."),
        ("h", "Video reactive mode"),
        ("p", "With {S8} lit, controls set how much **input brightness** modulates each parameter, pixel by pixel. Turn {S8} off to edit the parameters again. The modulation stays active. {F8} has no video amount."),
        ("try", "Exercises", ["Set a video amount on {F4} and move a light through the frame."]),
    ]},

    # ---- part 4 -------------------------------------------------------------
    {"part": "4", "title": "Automation", "intro": "Record control movements as a loop, or generate them with the randomizer.",
     "will": ["Motion looper", "Randomizer amounts", "Randomizer settings", "Layering"]},

    {"part": "4", "title": "Motion looper", "blocks": [
        ("p", "The motion looper records all knob and slider movements and plays them back as a loop."),
        ("controller", {"marks": [(1, "M8", "TAP"), (2, "F4", "SLIDE")], "lit": ["M8"]}, "Button M8 and slider 4"),
        ("steps", [
            ("TAP", "{M8} on. Recording starts."),
            ("SLIDE", "Move one or more controls."),
            ("TAP", "{M8} off. The loop plays from its start immediately."),
            ("LOOK", "The recorded movement repeats."),
        ]),
        ("cards", [
            ("Loop length", "The length of the recording, up to **30 seconds**. At 30 seconds, recording stops and the loop starts by itself."),
            ("Overriding a control", "Move a looping control until it picks up. Its recorded motion is replaced by the new position. Other controls keep looping."),
            ("Recording again", "A new recording starts from the current values and replaces the **whole** previous loop. There is no overdub."),
            ("Clearing", "{RESET} clears the loop and resets all parameters."),
        ]),
        ("tip", "SYNCING TO MUSIC", "There is no tempo sync. Start and stop the recording on the beat to get a loop with the right length."),
        ("oops", "NOTHING WAS RECORDED", "Movements are only recorded while {S8}, {LOW}, {MID} and {HIGH} are off. The control may also not have reached its pickup point."),
        ("try", "Exercises", ["Record a slow {F4} sweep.", "Record several controls in one pass."]),
    ]},

    {"part": "4", "title": "Randomizer amounts", "blocks": [
        ("p", "The randomizer is a step sequencer with random values. It offsets each parameter around its current value, in a pattern that repeats every **8 seconds**."),
        ("controller", {"marks": [(1, "LOW", "TAP"), (1, "MID", "TAP"), (2, "F4", "SLIDE"), (3, "F6", "SLIDE")], "lit": ["LOW", "MID"], "at": {"F4": 100, "F6": 100}}, "LOW and MID lit, with sliders 4 and 6 raised"),
        ("steps", [
            ("TAP", "{LOW} **and** {MID} on. Controls now set the random amount per parameter."),
            ("SLIDE", "{F4} through the center, then away from it. Distance from center sets the amount."),
            ("SLIDE", "Repeat for {F6} or any other control."),
            ("TAP", "{LOW} and {MID} off. The controls set parameters again."),
        ]),
        ("pictures", [("rnd1", "0 s"), ("rnd2", "1 s"), ("rnd3", "2 s"), ("rnd4", "3 s")]),
        ("tip", "THE KNOB STILL SETS THE BASE VALUE", "Random values are chosen around the current knob or loop value, and stay within the control's range. Range buttons also scale the random amount."),
        ("h", "Turning it off"),
        ("p", "**One parameter:** light {LOW} and {MID} and return its control to zero (center for bipolar, fully left or down for unipolar). **All parameters:** use the pattern knob (see **Randomizer settings**), or {RESET}, which also resets everything else."),
    ]},

    {"part": "4", "title": "Randomizer settings", "blocks": [
        ("p", "With {MID} and {HIGH} lit, three knobs set the randomizer. Other controls have no effect in this mode."),
        ("controller", {"marks": [("A", "K1", "TURN"), ("B", "K2", "TURN"), ("C", "K8", "TURN")], "lit": ["MID", "HIGH"], "at": {"K1": 64, "K2": 0, "K8": 20}}, "MID and HIGH lit, with knobs 1, 2 and 8 marked"),
        ("table", ["Knob", "Setting", "Fully left", "Fully right", "Default"], [
            ["A {K1}", "steps per 8 seconds: 4, 8, 16 or 32", "4", "32", "16"],
            ["B {K2}", "glide between steps", "instant", "continuous", "instant"],
            ["C {K8}", "pattern", "**off**", "pattern 127", "pattern 1"],
        ]),
        ("tip", "OFF SWITCH AND RECALL", "{K8} fully left turns the randomizer off and keeps the amounts. A given {K8} position always gives the same pattern, so patterns can be recalled."),
        ("oops", "A SETTING DOESN'T CHANGE", "Pickup applies here too. Sweep the knob from fully left to fully right."),
        ("h", "Layering"),
        ("p", "All sources can act on the same parameter. They are applied in this order:"),
        ("table", ["Order", "Source", "Effect"], [
            ["1", "knob or motion loop", "sets the base value"],
            ["2", "randomizer", "picks a value around the base"],
            ["3", "audio bands and input brightness", "add modulation on top"],
        ]),
        ("try", "Exercise", ["Load a patch from Part 2, loop {F3}, randomize {F6}, and assign the low band to {F4}."]),
    ]},

    # ---- reference ----------------------------------------------------------
    {"part": "help", "title": "Troubleshooting", "blocks": [
        ("table", ["Symptom", "Cause and fix"], [
            ["Unknown state", "Do a **full reset**: all buttons off, {RESET} on and off, then {CLEAR}."],
            ["One control has no effect", "It hasn't reached its pickup point. Sweep the full range."],
            ["No control changes the picture", "{LOW}, {MID}, {HIGH} or {S8} is lit, so controls are setting amounts. If they are off, check the controller's USB cable and restart the app."],
            ["Only the input is visible", "Raise {K1} or turn {K2} right. The luma key needs dark areas in the input."],
            ["Output frozen or a solid color", "Lower {K1}, then tap {CLEAR}."],
            ["Output too bright", "Lower {K5} and {K8}."],
            ["Output is black", "Check the video source. Return {K2} to center. Turn off {SET}."],
            ["Wrong camera, or color bars", "Switch the video source, see **Setup**. Color bars usually mean the capture stick has no HDMI signal."],
            ["Strobing", "{K2} or {K6} is negative. Return it to center or slightly right."],
            ["Parameters move by themselves", "A motion loop, the randomizer or audio modulation is active. {RESET} stops all three."],
            ["No response to audio", "Check the input level and the audio input (see **Setup**), and that an amount is set. If `)` was pressed on a keyboard, restart the app."],
            ["{CLEAR} doesn't work", "Move any other control, then tap until the button lights."],
            ["Movement is too coarse", "A range button is lit. R is ×10."],
            ["Ranges too wide with no range button lit", "Feedforward ({R8}) was used. Restart the app."],
            ["Low frame rate, or a lightning bolt on screen", "The Pi is short of power. See **Setup**."],
        ]),
    ]},

    {"part": "help", "title": "Setup", "blocks": [
        ("table", ["Topic", "Details"], [
            ["Hardware", "Raspberry Pi 3B, USB camera or USB video capture device, Korg nanoKONTROL2, HDMI display. Connect everything before power."],
            ["Video source", "At startup the app opens a capture device if there is one, otherwise a webcam, in any USB port. To switch to the next source, press `8` on a keyboard, or light {LOW} and {HIGH} and tap {CLEAR}. This also finds video and audio devices plugged in later. A new microphone can take up to 10 seconds to respond."],
            ["Power", "Use a 5.1 V, 2.5 A supply. Undervoltage halves the processor speed. `vcgencmd get_throttled` prints `throttled=0x0` if there has been none since boot."],
            ["MIDI", "Knobs send CC 16–23 and **sliders CC 120–127**. Buttons use Korg's default CC numbers in **toggle** mode (127, then 0). Configure this in Korg Kontrol Editor. The app opens the first MIDI device found at startup."],
            ["Audio input", "Chosen at startup, and again when you switch the video source: a USB sound card or microphone if there is one, otherwise a webcam's microphone, otherwise the sound of the capture device. A webcam can supply only the sound while the picture comes from HDMI. The app has no audio output."],
            ["Start and stop", "If the Pi is configured to start `pi/switch_apps.py`, the app runs at boot. Light {LOW}, {MID}, {HIGH}, {PLAY} and {REC} together to stop it and open the **app menu**: {CLEAR} and {RESET} move, {WRAP} selects. Select auto waaave to restart it, another VSERPI app, reboot or shut down. Then turn the five buttons off. Esc on a keyboard also opens the menu."],
            ["Storage", "Settings, amounts and loops are not saved. They are lost when the app closes."],
            ["Processing", "640x480 internally, 720x480 output, 30 fps."],
            ["Known issues", "The {MID} amount on {F1} follows the low band. Feedforward's wider ranges persist until a restart. Each MARKER button switches two functions."],
        ]),
        ("p", "auto_waaave was created by [Andrei Jay](https://andreijaycreativecoding.com/AUTO-WAAAVE-MANUAL). This fork adds the randomizer, reworks the motion looper and pickup, and renders faster."),
    ]},

    {"part": "help", "title": "Keyboard and code settings", "blocks": [
        ("h", "Keyboard"),
        ("p", "Keys offset the parameters, on top of the knobs. Steps are small, so hold the key down. `!` resets the keyboard offsets (except `;` and `'`) and clears the delay line."),
        ("table", ["Keys", "Parameter", "Keys", "Parameter"], [
            ["`k` `,`", "luma key", "`s` `x`", "X displace"],
            ["`j` `m`", "mix", "`d` `c`", "Y displace"],
            ["`f` `v`", "hue", "`a` `z`", "Z displace"],
            ["`g` `b`", "saturation", "`q` `w`", "rotate"],
            ["`h` `n`", "brightness", "`e` `r`", "hue mod"],
            ["`o` `p`", "temporal mix", "`t` `y`", "hue offset"],
            ["`;` `'`", "temporal resonance", "`u` `i`", "hue LFO"],
            ["`l` `.`", "sharpen", "`[` `]`", "delay"],
            ["`1`", "clear the delay line", "`5` `6`", "vertical, horizontal mirror"],
            ["`2` `3` `4`", "brightness, hue, saturation invert", "`7`", "toroidal wrap"],
            ["`8`", "next video source, and look for audio inputs again", "", ""],
        ]),
        ("oops", "AVOID THE ) KEY", "It normalizes audio levels to 0 to 1, but the app still divides them by 200. Audio modulation drops to almost nothing until the app is restarted."),
        ("h", "Compile-time settings"),
        ("p", "Edit these in `AUTO_WAAAVE_4_5/src`, then run `make` on the Pi. They are untested on the Pi in this version, so keep a copy of the working build."),
        ("table", ["Setting", "Where", "Effect"], [
            ["Delay length", "`framebufferLength` in `ofApp.cpp`", "Number of stored frames, 30 per second. Longer delays use more GPU memory, so lower the resolution first."],
            ["Internal resolution", "`scaleswitch=0`, `width=320` **and** `height=240` in `ofApp.cpp`", "Leaves memory for `framebufferLength=120`, a 4-second delay. Change all three, or the input only fills a quarter of the frame. HD aspect no longer works."],
            ["Output size", "`settings.setSize` in `main.cpp`", "Should match the Pi's HDMI mode. Internal resolution stays at 640x480, so a larger output adds no detail."],
        ]),
    ]},

    {"part": "help", "title": "Knobs and sliders", "blocks": [
        ("table", ["Control", "Parameter", "CC", "Zero", "Range", "S, M, R"], [
            ["{K1}", "Luma key threshold", "16", "left", "0 to 1", ""],
            ["{K2}", "Mix", "17", "center", "-2 to 2", ""],
            ["{K3}", "Hue multiplier", "18", "center", "0.75 to 1.25", ""],
            ["{K4}", "Saturation multiplier", "19", "center", "0.8 to 1.2", ""],
            ["{K5}", "Brightness multiplier", "20", "center", "0.8 to 1.2", ""],
            ["{K6}", "Temporal filter mix", "21", "center", "-1.1 to 1.1", ""],
            ["{K7}", "Temporal filter resonance", "22", "left", "0 to 1", ""],
            ["{K8}", "Sharpen", "23", "left", "0 to 0.5", ""],
            ["{F1}", "X displace", "120", "center", "±1% of width", "×2, ×5, ×10"],
            ["{F2}", "Y displace", "121", "center", "±1% of height", "×2, ×5, ×10"],
            ["{F3}", "Z displace (zoom)", "122", "center", "0.95 to 1.05", "×2, ×5, ×10"],
            ["{F4}", "Rotate", "123", "center", "±18°", "×2, ×5, ×10"],
            ["{F5}", "Hue mod", "124", "down", "0 to 4", "×½, ×⅓, ×¼"],
            ["{F6}", "Hue offset", "125", "center", "±0.25 (90°)", "×2, ×4, ×8"],
            ["{F7}", "Hue LFO", "126", "center", "±0.25", "×2, ×4, ×8"],
            ["{F8}", "Delay", "127", "down", "0 to 59 frames", ""],
        ]),
        ("p", "Ranges are for feedback mode. The S, M and R buttons next to sliders 1 to 7 send CC 32–38, 48–54 and 64–70."),
        ("h", "Knob positions"),
        ("table", ["O'clock", "9", "10", "11", "12", "1", "2", "3"], [["MIDI value", "21", "35", "49", "64", "78", "92", "106"]]),
    ]},

    {"part": "help", "title": "Buttons", "blocks": [
        ("controller", {"lit": ["LOW", "MID", "HIGH", "S8", "M8", "R8"]}, "The mode buttons are lit"),
        ("table", ["Button", "Function", "CC"], [
            ["{LOW}", "controls set low band amounts", "43"],
            ["{MID}", "controls set mid band amounts", "44"],
            ["{HIGH}", "controls set high band amounts", "42"],
            ["{LOW} + {MID}", "controls set **randomizer** amounts", "43, 44"],
            ["{MID} + {HIGH}", "**randomizer** settings: {K1} steps, {K2} glide, {K8} pattern or off", "44, 42"],
            ["{LOW} + {HIGH}", "no amounts of its own: the last one lit applies. {CLEAR} also switches to the next video source and looks for audio inputs again", "43, 42"],
            ["{LOW} + {MID} + {HIGH} + {PLAY} + {REC}", "stop the app and open the **app menu**, if the Pi has it. See **Setup**", "43, 44, 42, 41, 45"],
            ["{S8}", "controls set video reactive amounts", "39"],
            ["{M8}", "**motion looper**: on records, off plays", "55"],
            ["{R8}", "feedforward", "71"],
            ["{PLAY}", "horizontal mirror", "41"],
            ["{REC}", "vertical mirror", "45"],
            ["{WRAP}", "toroidal wrap", "46"],
            ["{SET}", "brightness invert **and** luma key invert", "60"],
            ["{MARKL}", "saturation invert **and** mirror wrap", "61"],
            ["{MARKR}", "hue invert **and** HD aspect", "62"],
            ["{CLEAR}", "clear the delay line", "58"],
            ["{RESET}", "reset parameters, amounts, loop and randomizer. Toggles are unchanged", "59"],
        ]),
    ]},
]
