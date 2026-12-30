"""The text of the guide. Run make_guide.py after a change.

In text, {K1} is a knob, {F1} a slider and {M8}, {LOW}... a button. **bold** and `screen text` also work.
Every recipe was rendered with the real app: "at" holds the MIDI values that made its picture.
"""

TITLE = "auto waaave"
SUBTITLE = "Turn your camera into swirls, rainbows and robot dance parties"

KNOBS = {
    "K1": {"short": "KEY", "two_way": False},
    "K2": {"short": "MIX", "two_way": True},
    "K3": {"short": "HUE", "two_way": True},
    "K4": {"short": "COLOUR", "two_way": True},
    "K5": {"short": "BRIGHT", "two_way": True},
    "K6": {"short": "SMEAR", "two_way": True},
    "K7": {"short": "SMEAR BOOST", "two_way": False},
    "K8": {"short": "SHARP", "two_way": False},
}
SLIDERS = {
    "F1": {"short": "SIDEWAYS", "two_way": True},
    "F2": {"short": "UP-DOWN", "two_way": True},
    "F3": {"short": "ZOOM", "two_way": True},
    "F4": {"short": "SPIN", "two_way": True},
    "F5": {"short": "FEWER COLOURS", "two_way": False},
    "F6": {"short": "RAINBOW", "two_way": True},
    "F7": {"short": "RAINBOW WOBBLE", "two_way": True},
    "F8": {"short": "DELAY", "two_way": False},
}
BUTTONS = {
    "LOW": "◀◀ LOW", "MID": "▶▶ MID", "HIGH": "■ HIGH", "PLAY": "▶ PLAY", "REC": "● REC",
    "WRAP": "CYCLE", "CLEAR": "◀ TRACK", "RESET": "TRACK ▶",
    "SET": "MARKER SET", "MARKL": "◀ MARKER", "MARKR": "MARKER ▶",
}

PARTS = {
    "start": {"label": "START", "name": "Read me first", "colour": "#22222c"},
    "1": {"label": "PART 1", "name": "Meet it", "colour": "#2f7bff"},
    "2": {"label": "PART 2", "name": "Make pictures", "colour": "#f2620f"},
    "3": {"label": "PART 3", "name": "Dance to music", "colour": "#a53df5"},
    "4": {"label": "PART 4", "name": "Robot helpers", "colour": "#12a05b"},
    "help": {"label": "HELP!", "name": "Fix it and look it up", "colour": "#f0305f"},
}


def recipe(title, line, picture, steps, at, lit=(), tip=None, more=None):
    marks = [(n, control, kind) for n, (kind, control, _) in enumerate(steps, 1)]
    return {"part": "2", "title": title, "blocks": [
        ("p", line + " Do **Start fresh** from Part 1 first."),
        ("pictures", [("plain", "Before"), (picture, "After")]),
        ("controller", {"marks": marks, "lit": lit, "at": at}, f"Controller settings for {title}"),
        ("steps", [(kind, text) for kind, _, text in steps]),
        ("tip",) + tip,
        ("mission", title.replace("Recipe: ", ""), more),
    ]}


KEY10 = ("TURN", "K1", "{K1} to 10 o'clock.")

PAGES = [
    {"part": "start", "title": "How this book works", "blocks": [
        ("p", "This book is like a LEGO manual for video. Pictures of the controller have **numbered dots**. Do the dots in order and something cool happens."),
        ("h", "The dots"),
        ("steps", [
            ("TAP", "Press a button and let go. Its light goes on. Tap again and it goes off."),
            ("TURN", "Turn a knob."),
            ("SLIDE", "Push a slider up or down."),
            ("LOOK", "Watch the screen."),
        ]),
        ("h", "How things are written"),
        ("table", ["You see", "It means"], [
            ["{K1}", "the first knob from the left"],
            ["{F3}", "the third slider from the left"],
            ["{M8}", "the button marked M, next to slider 8"],
            ["{LOW}", "a button in the block on the left"],
            ["10 o'clock", "point the knob where a clock's hour hand would be. **12 o'clock** is straight up"],
        ]),
        ("oops", "FLASHING PICTURES", "auto waaave can make fast flashing patterns. Flashing can make some people ill, especially people with epilepsy. Tell people before you show it. If you feel strange, look away and stop."),
        ("mission", "Missions", ["Every few pages there is a mission. Tick the box when you've done it.", "There are no wrong answers. If it looks cool, it IS cool."]),
    ]},

    # ---- part 1 -------------------------------------------------------------
    {"part": "1", "title": "Meet it", "intro": "A little computer that paints with your camera.",
     "will": ["Find out what video feedback is", "Meet the knobs, sliders and buttons", "Switch it on", "Make your first trail", "Learn the secret of sleepy knobs"]},

    {"part": "1", "title": "What does it do?", "blocks": [
        ("p", "Have you ever stood between two mirrors and seen yourself again and again and again? auto waaave does that with **video**."),
        ("p", "It takes the picture from your camera and mixes in the picture it made **a moment ago**. Then it does it again, 30 times every second. Old pictures pile up behind the new one. That's called **feedback**."),
        ("pictures", [("plain", "What the camera sees"), ("trails", "With feedback"), ("rainbow", "Feedback, spinning and changing colour")]),
        ("h", "The magic trick"),
        ("p", "Every knob changes the **old** picture a tiny bit. The change happens again on every trip round, so tiny changes grow into giant ones."),
        ("cards", [
            ("Make it a bit bigger…", "…and it grows and grows into a tunnel."),
            ("Turn it a little…", "…and it keeps turning into a swirl."),
            ("Shift the colour a little…", "…and you get every colour of the rainbow."),
            ("Make it a bit darker…", "…and trails fade away like a comet's tail."),
        ]),
        ("tip", "SMALL MOVES WIN", "Because everything repeats, a tiny nudge is often better than a big push. Go slowly!"),
    ]},

    {"part": "1", "title": "Meet the controller", "blocks": [
        ("p", "This is a **nanoKONTROL2**. It has 8 knobs, 8 sliders and lots of buttons. We count from **1 to 8**, left to right. Don't try to remember it all!"),
        ("controller", {"labels": True}, "The nanoKONTROL2 with its eight knobs and sliders numbered"),
        ("table", ["Knob", "What it does to the old picture", "Slider", "What it does to the old picture"], [
            ["{K1}", "how much of it shows in dark places", "{F1}", "slides it left or right"],
            ["{K2}", "blends old and new", "{F2}", "slides it up or down"],
            ["{K3}", "stretches the colours", "{F3}", "makes it grow or shrink"],
            ["{K4}", "stronger or paler colour", "{F4}", "spins it"],
            ["{K5}", "brighter or darker", "{F5}", "uses fewer colours"],
            ["{K6}", "smears moving things", "{F6}", "shifts the colour every time round"],
            ["{K7}", "makes the smear stronger", "{F7}", "colours shift in waves"],
            ["{K8}", "crispy, glowing edges", "{F8}", "shows an older picture"],
        ]),
        ("cards", [
            ("One-way controls", "{K1} {K7} {K8} {F5} {F8} are **off** when they are all the way left or down."),
            ("Two-way controls", "All the others are **off in the middle**. Go one way or the other from there."),
        ]),
    ]},

    {"part": "1", "title": "Switch it on", "blocks": [
        ("steps", [
            ("DO", "Plug in the screen, the camera or video box, and the controller **first**."),
            ("DO", "Plug in the power **last**."),
            ("LOOK", "Wait a minute or two. auto waaave starts by itself and shows your camera."),
            ("TAP", "Turn off every light on the controller, so you start clean."),
        ]),
        ("h", "Your first trail"),
        ("controller", {"marks": [(1, "K1", "TURN"), (3, "CLEAR", "TAP")], "at": {"K1": 35}}, "Knob 1 at 10 o'clock"),
        ("steps", [
            ("TURN", "{K1} all the way left, then slowly to 10 o'clock."),
            ("LOOK", "Wave something bright in front of something dark. It leaves a trail!"),
            ("TAP", "{CLEAR} wipes the trails away."),
        ]),
        ("pictures", [("plain", "{K1} all the way left"), ("trails", "{K1} at 10 o'clock")]),
        ("tip", "WHY DARK PLACES?", "{K1} swaps the **dark** parts of the camera picture for the old picture. Bright things stay on top. A bright toy and a dark room work best."),
        ("oops", "THE WHOLE SCREEN IS STUCK?", "The knob is too high, so everything counts as dark. Turn {K1} left a bit."),
    ]},

    {"part": "1", "title": "The secret: sleepy knobs", "blocks": [
        ("p", "Sometimes you turn a knob and **nothing happens**. It's not broken. It's asleep!"),
        ("p", "The program remembers a number for each knob. If the real knob is somewhere else, the picture would jump. So the knob sleeps until you turn it **past the number it remembers**. Then it wakes up."),
        ("cards", [
            ("Wake a one-way knob", "Turn it all the way left, then turn it up."),
            ("Wake a two-way knob", "Turn it through the middle."),
        ]),
        ("p", "That's after a reset. Any other time, sweep the knob slowly from one end to the other. It wakes up on the way."),
        ("h", "Start fresh"),
        ("controller", {"marks": [(2, "RESET", "TAP"), (4, "CLEAR", "TAP")], "lit": ["RESET"]}, "The two TRACK buttons"),
        ("steps", [
            ("TAP", "Turn off every button that's lit."),
            ("TAP", "{RESET} so it lights. Every knob, sound setting, loop and robot goes back to zero."),
            ("TAP", "{RESET} again to turn its light off."),
            ("TAP", "{CLEAR} to wipe the picture."),
        ]),
        ("oops", "ONE TAP DOES NOTHING?", "{RESET} and {CLEAR} only work when their light goes **on**. If it was already on, tap twice. {CLEAR} also needs you to move another control before it works again."),
        ("mission", "Wake up!", ["Do a full Start fresh.", "Turn {K1} until it wakes up. Where was it hiding?"]),
    ]},

    # ---- part 2 -------------------------------------------------------------
    {"part": "2", "title": "Make pictures", "intro": "Move it, colour it, fold it. Then try the recipe cards.",
     "will": ["Zoom, spin and slide", "Paint with rainbows", "Blend, smear and make zebra stripes", "Go back in time", "Use mirrors and magic walls", "Cook six picture recipes"]},

    {"part": "2", "title": "Move it", "blocks": [
        ("p", "Start with a trail ({K1} at 10 o'clock). Then move **one** slider a tiny bit away from the middle."),
        ("cards", [
            ("{F3}", "Down: the old picture grows and rushes past you. Up: it shrinks into the distance."),
            ("{F4}", "Spins it. Up goes one way, down goes the other."),
            ("{F1}", "Trails fly sideways."),
            ("{F2}", "Trails fly up or down."),
        ]),
        ("h", "Super powers: S, M and R"),
        ("p", "Sliders 1 to 4 have three little buttons next to them. They make that slider **stronger**. Light one at a time."),
        ("controller", {"marks": [(1, "F4", "SLIDE"), (2, "S4", "TAP"), (3, "M4", "TAP"), (4, "R4", "TAP")], "at": {"F4": 100}}, "Slider 4 and its S, M and R buttons"),
        ("pictures", [("spin0", "no light: small"), ("spinS", "S: 2 times"), ("spinM", "M: 5 times"), ("spinR", "R: 10 times")]),
        ("oops", "NOTHING CHANGES WHEN I TAP S, M OR R?", "The button changes what the slider **can** do. Wiggle the slider to use the new power. If two are lit, the strongest one wins."),
        ("mission", "Mover", ["Make a tunnel you fall into.", "Make {F4} spin with R. How many copies can you see?"]),
    ]},

    {"part": "2", "title": "Colour it", "blocks": [
        ("p", "These change the old picture's colours. They look best when the picture is moving, so add a little {F3} first."),
        ("cards", [
            ("{F6}", "The rainbow maker. Each trip round, the colour moves on one step."),
            ("{F7}", "A wavy rainbow. Some colours move more than others."),
            ("{F5}", "Cuts out colours. Try it together with {F6} for gold and speckles."),
            ("{K3}", "Stretches or squeezes the colours."),
            ("{K4}", "Right: super strong colour. Left: fades to grey."),
            ("{K5}", "Left: trails fade away. Right: trails glow brighter and brighter."),
            ("{K8}", "Crisp, glowing edges. A little goes a long way!"),
            ("Stronger rainbows", "S, M and R next to sliders 6 and 7 make them 2, 4 and 8 times stronger."),
        ]),
        ("pictures", [("rainbow", "{F6}"), ("gold", "{F6} and {F5}"), ("neon", "{F6} and {K8}")]),
        ("tip", "SLIDER 5 IS BACKWARDS", "It is strongest with **no** lights on. S, M and R make it gentler."),
        ("p", "**Opposites:** {SET}, {MARKL} and {MARKR} flip brightness, colour strength and colour. Each also does a **second job**. See **Buttons with two jobs**."),
        ("mission", "Painter", ["Find a setting that looks like fire."]),
    ]},

    {"part": "2", "title": "Blend", "blocks": [
        ("p", "{K1} only paints in dark places. {K2} blends the old picture into the **whole** picture, bright parts too. Start fresh and try it on its own first."),
        ("controller", {"marks": [(1, "K2", "TURN")], "at": {"K2": 92}}, "Knob 2 at 2 o'clock"),
        ("steps", [
            ("TURN", "{K2} through the middle to wake it up."),
            ("TURN", "Slowly right, to 2 o'clock. You turn see-through, with soft trails."),
            ("TURN", "Now left, to 10 o'clock. The old picture is **taken away** and you get flickering stripes."),
        ]),
        ("pictures", [("mixblend", "{K2} 2 o'clock"), ("mixstripes", "{K2} 10 o'clock")]),
        ("tip", "THE BEST SPOT", "Between 1 and 2 o'clock. Add a little {F3} or {F6} and the blend drifts and changes colour."),
        ("oops", "FLASHING, OR ALL BLACK?", "{K2} and {K6} can **flash fast** when they are left of the middle. Warn people first. If the picture goes black, {K2} is too far right. Turn it back to 2 o'clock or less."),
        ("mission", "Ghost", ["Be so see-through that you can only just be seen."]),
    ]},

    {"part": "2", "title": "Smear", "blocks": [
        ("p", "{K6} blurs things that move, like a long photo. It always uses the picture from just before, so {F8} and the other sliders don't move it."),
        ("cards", [
            ("{K6}", "Right: a soft blur. Left: stripes and flicker."),
            ("{K7}", "Makes the smear brighter and more colourful. It does nothing until {K6} is on."),
        ]),
        ("h", "Mix it with a rainbow"),
        ("controller", {"marks": [(1, "K1", "TURN"), (2, "F3", "SLIDE"), (3, "F6", "SLIDE"), (4, "K7", "TURN"), (5, "K6", "TURN")], "at": {"K1": 35, "F3": 30, "F6": 78, "K7": 64, "K6": 92}}, "A rainbow with smear"),
        ("steps", [
            ("TURN", "{K1} to 10 o'clock."),
            ("SLIDE", "{F3} to a quarter of the way up."),
            ("SLIDE", "{F6} a little above the middle."),
            ("TURN", "{K7} to 12 o'clock."),
            ("TURN", "{K6} to 2 o'clock, then to 9 o'clock."),
        ]),
        ("pictures", [("smearlong", "just {K6}"), ("smearboost", "{K6} and {K7}"), ("smearcloud", "melted rainbow"), ("smearzebra", "zebra")]),
        ("mission", "Smearer", ["Find a zebra pattern you like."]),
    ]},

    {"part": "2", "title": "Time travel", "blocks": [
        ("p", "auto waaave remembers the last **2 seconds** of pictures. {F8} picks how far back it looks. Down is just now. Up is 2 seconds ago."),
        ("pictures", [("trails", "{F8} down: one long trail"), ("clones", "{F8} up: separate copies"), ("ghostdelay", "Ghost mode: one ghost")]),
        ("controller", {"marks": [(1, "K1", "TURN"), (2, "F8", "SLIDE"), (3, "R8", "TAP")], "at": {"K1": 35, "F8": 90}}, "Knob 1, slider 8 and button R8"),
        ("steps", [("TURN", "{K1} to 10 o'clock."), ("SLIDE", "{F8} about two thirds up. Move, and see your copies follow you."),
                   ("TAP", "{R8} for ghost mode (below). Tap it again to go back.")]),
        ("h", "Ghost mode"),
        ("p", "With {R8} lit, it remembers the **camera** and not the finished picture. You get one ghost, not a hundred. Try {K2} at 1 o'clock."),
        ("oops", "EVERYTHING GOT STRONGER?", "Ghost mode makes the sliders and colour knobs stronger, and they **stay** that way after you turn it off. Restart auto waaave to get the gentle ones back."),
        ("mission", "Time traveller", ["High-five yourself from 1 second ago."]),
    ]},

    {"part": "2", "title": "Mirrors and magic walls", "blocks": [
        ("p", "What happens at the edge of the picture? You decide."),
        ("controller", {"marks": [(1, "PLAY", "TAP"), (2, "REC", "TAP"), (3, "WRAP", "TAP"), (4, "MARKL", "TAP")]}, "The mirror and wall buttons"),
        ("steps", [
            ("TAP", "{PLAY} folds the old picture left to right, like a butterfly."),
            ("TAP", "{REC} folds it top to bottom. Use both for a kaleidoscope."),
            ("TAP", "{WRAP} is a magic door: leave on one side, come back on the other."),
            ("TAP", "{MARKL} turns the edges into mirrors. It also flips colour strength."),
        ]),
        ("pictures", [("butterfly", "Both folds"), ("wrapslide", "The magic door")]),
        ("tip", "THEY'RE NOT PLAY AND RECORD", "The ▶ and ● buttons are mirrors here. To record your moves, use {M8}. That's in Part 4."),
        ("oops", "THE EDGE MIRRORS DO NOTHING?", "The magic door wins if both are on. Turn {WRAP} off. You also need the picture to reach the edge, so zoom or slide it."),
        ("mission", "Architect", ["Build a kaleidoscope with both folds and {F4}.", "Send your trail out one side and back in the other."]),
    ]},

    {"part": "2", "title": "Buttons with two jobs", "blocks": [
        ("p", "The three MARKER buttons each do **two things at once**. You can't have one without the other."),
        ("controller", {"marks": [("A", "SET", "TAP"), ("B", "MARKL", "TAP"), ("C", "MARKR", "TAP")]}, "The three MARKER buttons"),
        ("table", ["Button", "Job 1: flips the old picture", "Job 2"], [
            ["A {SET}", "dark becomes bright", "{K1} paints in **bright** places, not dark ones. Turning it right paints **less**"],
            ["B {MARKL}", "strong colours become pale", "the edges of the picture become mirrors"],
            ["C {MARKR}", "colours run backwards", "for **widescreen** cameras: fixes people who look too thin. With other cameras they look too wide"],
        ]),
        ("pictures", [("brightkey", "{SET}: the pattern is inside the bright things"), ("edges", "{MARKL}: mirrors fill the corners"), ("crop", "{MARKR}: wider, right side cut off")]),
        ("h", "Try them"),
        ("steps", [
            ("TAP", "{SET} on, {K1} to 12 o'clock, {F3} a quarter of the way up, {F6} just above the middle. Bright things turn into windows."),
            ("TAP", "{SET} off. {MARKL} on, {R4} on, {K1} to 10 o'clock and {F4} a little above the middle."),
        ]),
        ("mission", "Double agent", ["Fill just your T-shirt with a pattern.", "Use {MARKL} to fill the whole screen, right into the corners."]),
    ]},

    recipe("Recipe: Comet", "Bright things get a glowing tail that fades away. Simple and beautiful.", "comet",
           [KEY10, ("TURN", "K5", "{K5} to 9 o'clock.")], {"K1": 35, "K5": 21},
           tip=("LONGER TAILS", "Move {K5} closer to the middle. In the middle the tail never fades."),
           more=["Draw your name in the air with a torch.", "Make the tail as long as you can without it getting stuck."]),
    recipe("Recipe: Big swirl", "Everything twists out from the middle, like water going down a plughole, backwards.", "swirl",
           [KEY10, ("SLIDE", "F3", "{F3} to a quarter of the way up."), ("SLIDE", "F4", "{F4} to two thirds up."), ("TURN", "K5", "{K5} to 11 o'clock.")],
           {"K1": 35, "F3": 30, "F4": 85, "K5": 49},
           tip=("LEVEL UP", "Put {F3} above the middle and the swirl sucks everything **in**."),
           more=["Spin it the other way.", "Put your face right in the middle."]),
    recipe("Recipe: Rainbow road", "The big swirl, painted in every colour there is. This one is on the cover!", "rainbow",
           [KEY10, ("SLIDE", "F3", "{F3} to a quarter of the way up."), ("SLIDE", "F4", "{F4} to two thirds up."), ("SLIDE", "F6", "{F6} a little above the middle.")],
           {"K1": 35, "F3": 30, "F4": 85, "F6": 78},
           tip=("STRIPES", "The further {F6} is from the middle, the thinner the stripes."),
           more=["Make fat stripes, then thin ones.", "Add {F7}. What changes?"]),
    recipe("Recipe: Butterfly", "Fold the picture both ways and it looks the same on every side.", "butterfly",
           [KEY10, ("TAP", "PLAY", "{PLAY} on."), ("TAP", "REC", "{REC} on."), ("SLIDE", "F3", "{F3} to a quarter of the way up."), ("SLIDE", "F6", "{F6} a little above the middle.")],
           {"K1": 35, "F3": 30, "F6": 78}, lit=["PLAY", "REC"],
           tip=("LEVEL UP", "Move {F4} **very** slowly. The whole pattern folds and unfolds."),
           more=["Make a monster face.", "Try it with only one fold on."]),
    recipe("Recipe: Flower", "Each copy turns a big step, and they land in a ring like petals.", "spinM",
           [KEY10, ("TAP", "M4", "{M4} on."), ("SLIDE", "F4", "{F4} to three quarters up."), ("SLIDE", "F3", "{F3} to three quarters up."), ("SLIDE", "F6", "{F6} just above the middle.")],
           {"K1": 35, "F3": 100, "F4": 100, "F6": 74}, lit=["M4"],
           tip=("COUNT THE PETALS", "Tiny moves of {F4} change how many petals there are."),
           more=["Make a flower with 3 petals.", "Make one with so many petals it's a wheel."]),
    recipe("Recipe: Neon", "Glowing lines like a sign at the fair. {K8} draws a bright line round every edge.", "neon",
           [KEY10, ("SLIDE", "F3", "{F3} to a quarter of the way up."), ("SLIDE", "F6", "{F6} just above the middle."), ("TURN", "K8", "{K8} to 11 o'clock.")],
           {"K1": 35, "F3": 30, "F6": 74, "K8": 49},
           tip=("TOO MUCH?", "If the screen fills with noise, turn {K8} down and tap {CLEAR}."),
           more=["Invent your own recipe. Write it here: ______________________", "Give it a name: ______________________"]),

    # ---- part 3 -------------------------------------------------------------
    {"part": "3", "title": "Dance to music", "intro": "Let the music turn the knobs for you.",
     "will": ["Learn about low, mid and high sounds", "Make the picture jump to the kick drum", "Let bright things push the picture around"]},

    {"part": "3", "title": "Low, mid and high", "blocks": [
        ("p", "auto waaave **listens**. It splits the sound into three teams, and each team has a button."),
        ("table", ["Button", "Team", "Listen for"], [
            ["{LOW}", "low sounds", "kick drum, bass, footsteps, BOOM"],
            ["{MID}", "middle sounds", "voices, guitars, piano"],
            ["{HIGH}", "high sounds", "hi-hats, shakers, tss-tss-tss"],
        ]),
        ("p", "While a team's button is lit, the knobs change jobs. A knob now sets **how much that team pushes it**. Turn the button off and your knobs are normal again, but the music keeps pushing!"),
        ("h", "Boom! Your first beat"),
        ("controller", {"marks": [(1, "K1", "TURN"), (2, "K5", "TURN"), (3, "LOW", "TAP")], "lit": ["LOW"], "at": {"K1": 35, "K5": 21}}, "Knobs 1 and 5 and the LOW button"),
        ("steps", [
            ("TURN", "{K1} to 10 o'clock."),
            ("TURN", "{K5} to 9 o'clock. Short comet tails."),
            ("TAP", "{LOW} on."),
            ("TURN", "{K5} through the middle to wake it up, then to just before 1 o'clock."),
            ("TAP", "{LOW} off. Play something with a big kick drum!"),
        ]),
        ("pictures", [("beatoff", "Between kicks"), ("beaton", "BOOM!")]),
        ("tip", "WHY TURN IT DOWN FIRST?", "The music pushes **from where the knob is**. Start low, so there's room to jump up."),
    ]},

    {"part": "3", "title": "More music tricks", "blocks": [
        ("p", "You can use all three teams at once, on any knob or slider."),
        ("pictures", [("spinoff", "Quiet"), ("spinon", "The kick spins it")]),
        ("cards", [
            ("Kick = spin", "{LOW} on, {F4} up a bit, {LOW} off."),
            ("Hi-hat = sparkle", "{HIGH} on, {K8} up a tiny bit, {HIGH} off."),
            ("Voice = colour", "{MID} on, {F6} up a bit, {MID} off. Sing!"),
            ("Bass = zoom", "{LOW} on, {F3} down a bit, {LOW} off."),
        ]),
        ("tip", "WIGGLE BOTH WAYS", "Set {F3} a bit **below** the middle. Then let the kick push it **up**. It swings back and forth over the middle."),
        ("oops", "IT'S GONE CRAZY!", "Too much push. Light the team's button again and bring that knob back to zero: the middle for two-way ones, all the way left or down for one-way ones. Or tap {RESET} to clear everything."),
        ("h", "Let light push the picture"),
        ("p", "Light {S8} and the knobs set how much **bright parts of the camera** push the picture. Turn {S8} off when you've set it. It works for everything except {F8}."),
        ("mission", "DJ", ["Make the picture jump on every kick.", "Give each team its own job, all at once.", "Use {S8} and {F4}, then wave a torch."]),
    ]},

    # ---- part 4 -------------------------------------------------------------
    {"part": "4", "title": "Robot helpers", "intro": "You've only got two hands. Get some robots to help.",
     "will": ["Record your knob moves and loop them", "Set off the randomizer", "Mix loops, robots and music"]},

    {"part": "4", "title": "The looper", "blocks": [
        ("p", "The looper **remembers how you move the knobs** and plays it again and again. Your hands are free for something else!"),
        ("controller", {"marks": [(1, "M8", "TAP"), (2, "F4", "SLIDE")], "lit": ["M8"]}, "Button M8 and slider 4"),
        ("steps", [
            ("TAP", "{M8} on. It's recording!"),
            ("SLIDE", "Move a slider or knob. Move lots if you like."),
            ("TAP", "{M8} off. The loop starts **right away**, from the beginning."),
            ("LOOK", "The picture moves by itself!"),
        ]),
        ("cards", [
            ("How long?", "As long as you record, up to **30 seconds**. When it's full, it stops recording and starts looping by itself."),
            ("Change one knob", "Turn a knob that's looping. When it wakes up, its loop is gone and your hand is in charge. The other knobs keep looping."),
            ("Record again", "A new recording starts from what you see now and wipes **all** the old moves. You can't add on top."),
            ("Stop everything", "{RESET} wipes the loop."),
        ]),
        ("tip", "RECORD IN TIME", "Tap {M8} on a beat, count 8 beats, tap {M8} on the next beat. Now your loop fits the music."),
        ("oops", "IT DIDN'T RECORD?", "Were {S8}, {LOW}, {MID} or {HIGH} lit? The looper only hears knobs when they're all off. The knob may also have been asleep."),
        ("mission", "Looper", ["Loop a slow spin with {F4}.", "Loop four knobs in one recording."]),
    ]},

    {"part": "4", "title": "The randomizer", "blocks": [
        ("p", "A robot that turns the knobs for you. It jumps to surprise spots in a pattern that repeats every **8 seconds**."),
        ("controller", {"marks": [(1, "LOW", "TAP"), (1, "MID", "TAP"), (2, "F4", "SLIDE"), (3, "F6", "SLIDE")], "lit": ["LOW", "MID"], "at": {"F4": 100, "F6": 100}}, "LOW and MID lit, with sliders 4 and 6 raised"),
        ("steps", [
            ("TAP", "{LOW} **and** {MID}, so both are lit."),
            ("SLIDE", "Pass {F4} through the middle, then push it away. Further means wilder."),
            ("SLIDE", "Do the same with {F6}, or any knob you like."),
            ("TAP", "{LOW} and {MID} off. Watch the robot play!"),
        ]),
        ("pictures", [("rnd1", "now"), ("rnd2", "1 second later"), ("rnd3", "2 seconds later"), ("rnd4", "3 seconds later")]),
        ("tip", "YOU'RE STILL THE BOSS", "The robot jumps around **wherever you put the knob**. Move the knob and the robot moves with it."),
        ("h", "Turn it off"),
        ("p", "For **one** knob: light {LOW} and {MID} and bring that knob back to zero (the middle, or all the way left or down). For **everything**: see **Train your robot**, or tap {RESET}, which wipes all your other settings too."),
        ("mission", "Robot boss", ["Let the robot play three knobs at once.", "Take one knob away from it again."]),
    ]},

    {"part": "4", "title": "Train your robot", "blocks": [
        ("p", "Light {MID} and {HIGH} together. Now three knobs are the robot's settings, and the rest do nothing."),
        ("controller", {"marks": [("A", "K1", "TURN"), ("B", "K2", "TURN"), ("C", "K8", "TURN")], "lit": ["MID", "HIGH"], "at": {"K1": 64, "K2": 0, "K8": 20}}, "MID and HIGH lit, with knobs 1, 2 and 8 marked"),
        ("table", ["Knob", "What it sets", "Left", "Right"], [
            ["A {K1}", "How often it moves", "every 2 seconds", "4 times a second"],
            ["B {K2}", "How it moves", "jumps", "slides smoothly"],
            ["C {K8}", "Which pattern", "**robot off**", "127 patterns to pick from"],
        ]),
        ("p", "{K1} has four settings: 4, 8, 16 or 32 moves in 8 seconds. It starts at 16. Turn {MID} and {HIGH} off when you've finished."),
        ("tip", "THE ROBOT'S OFF SWITCH", "Turn {K8} **all the way left** and the robot stops. It remembers how wild each knob was, so turning {K8} up brings it all back. The same spot always gives the same pattern."),
        ("oops", "SETTINGS WON'T CHANGE?", "Sleepy knobs again. Sweep the knob from all the way left to all the way right to wake it up."),
        ("h", "Everybody together"),
        ("p", "Loops, robot and music all work **at the same time, even on the same knob**. The loop moves the knob, the robot jumps around that spot, and the music pushes on top."),
        ("mission", "The big show", ["Cook a recipe from Part 2.", "Loop {F3} going slowly up and down.", "Give the robot {F6}.", "Give the kick drum {F4}.", "Take a bow."]),
    ]},

    # ---- help ---------------------------------------------------------------
    {"part": "help", "title": "HELP! Fix-it page", "blocks": [
        ("p", "Something weird happening? Find it here."),
        ("table", ["What's wrong", "Try this"], [
            ["I'm totally lost", "Do **Start fresh**: all lights off, {RESET} on and off, then {CLEAR}."],
            ["A knob does nothing", "It's asleep. Sweep it from one end to the other. Check that {LOW}, {MID}, {HIGH} and {S8} are off."],
            ["No knob does anything", "Is a button in the {LOW} {MID} {HIGH} row lit? Turn it off. Still nothing: get a grown-up to check the controller cable, then restart."],
            ["I only see my camera", "Turn {K1} up. The old picture needs dark places to show."],
            ["The picture is frozen or one colour", "Turn {K1} left, then tap {CLEAR}."],
            ["Everything is too bright", "Turn {K5} left. Check {K8} is off."],
            ["Everything is black", "Check the camera. Turn {K2} to the middle, because it goes black when it is far right. If {SET} is lit, turn it off."],
            ["It flickers", "Turn {K2} and {K6} to the middle or a little to the right."],
            ["It moves by itself", "That's a loop, the robot or the music. {RESET} stops all three."],
            ["It doesn't hear my music", "Turn the music up. Check you set a push with {LOW}, {MID} or {HIGH}. Then ask a grown-up to check the sound cable. Did someone press `)` on a keyboard? Restart auto waaave."],
            ["{CLEAR} won't clear", "Move any knob first, then tap until its light goes on."],
            ["Trails are chunky or jumpy", "Look at the lights next to sliders 1 to 4. R is very strong."],
            ["Sliders are super strong with no lights on", "Ghost mode ({R8}) was used. Restart auto waaave."],
            ["It's slow, or a lightning bolt shows", "Not enough power. Get a grown-up and show them **For grown-ups**."],
        ]),
    ]},

    {"part": "help", "title": "For grown-ups", "blocks": [
        ("table", ["Topic", "What to know"], [
            ["Hardware", "Raspberry Pi 3B, a USB camera or USB video capture stick, a Korg nanoKONTROL2 and an HDMI screen. Connect everything before the power."],
            ["Power", "Use a good 5.1 V, 2.5 A supply. Phone chargers are often too weak, which halves the Pi's speed. `vcgencmd get_throttled` prints `throttled=0x0` when power has been fine since it started."],
            ["Controller setup", "The knobs must send MIDI CC 16–23 and the **sliders CC 120–127**. The buttons use Korg's usual CC numbers, but must be set to **toggle** (127, then 0). Change these with Korg's Kontrol Editor. The program uses the first MIDI device it finds at startup."],
            ["Sound", "It listens to the Pi's **default recording device**. The headphone jack on a Pi 3B is output only, so you need a USB sound card or a capture stick with sound. auto waaave plays no sound itself."],
            ["Starting and stopping", "If the Pi is set up to start it, it opens by itself. Esc on a keyboard closes it. To start it by hand, run `make run` in the `AUTO_WAAAVE_4_5` folder. Shut the Pi down with `sudo shutdown -h now` before unplugging it."],
            ["What is saved", "Nothing. Loops and settings are gone after a restart."],
            ["Known quirks", "The {MID} push on {F1} follows low sounds, not middle ones. Ghost mode's stronger ranges last until a restart. Three marker buttons each do two jobs."],
        ]),
        ("p", "auto_waaave was made by [Andrei Jay](https://andreijaycreativecoding.com/AUTO-WAAAVE-MANUAL). The looper that starts right away and the randomizer are new in this version."),
    ]},

    {"part": "help", "title": "Keyboard and code settings", "blocks": [
        ("h", "With a keyboard"),
        ("p", "Keys add to what the knobs do. Hold them down, because each press is a tiny step. `!` resets the keyboard changes (not `;` and `'`) and clears the picture."),
        ("table", ["Keys", "Change", "Keys", "Change"], [
            ["`k` `,`", "key", "`s` `x`", "sideways"],
            ["`j` `m`", "mix", "`d` `c`", "up-down"],
            ["`f` `v`", "hue", "`a` `z`", "zoom"],
            ["`g` `b`", "colour", "`q` `w`", "spin"],
            ["`h` `n`", "bright", "`e` `r`", "fewer colours"],
            ["`o` `p`", "smear", "`t` `y`", "rainbow"],
            ["`;` `'`", "smear boost", "`u` `i`", "rainbow wobble"],
            ["`l` `.`", "sharp", "`[` `]`", "delay"],
            ["`1`", "clear the picture", "`5` `6`", "fold top-bottom, left-right"],
            ["`2` `3` `4`", "flip brightness, colour, colour strength", "`7`", "magic door"],
        ]),
        ("oops", "DON'T PRESS )", "It changes how loud the program thinks the sound is, and the music almost stops pushing the picture. Only a restart fixes it."),
        ("h", "Settings in the code"),
        ("p", "These need a change in `AUTO_WAAAVE_4_5/src` and then `make` on the Pi. Nobody has tried them on a Pi with this version, so keep a copy of the working one."),
        ("table", ["Setting", "Where", "What it does"], [
            ["Delay length", "`framebufferLength` in `ofApp.cpp`", "How many pictures are remembered, 30 for each second. More uses more memory, so lower the resolution first."],
            ["Lower resolution", "`scaleswitch=0`, `width=320` **and** `height=240` in `ofApp.cpp`", "A blockier picture that leaves room for `framebufferLength=120`, a 4-second delay. Change all three, or the picture is squeezed into a corner. {MARKR} no longer crops."],
            ["Output size", "`settings.setSize` in `main.cpp`", "The size sent to the screen, 720x480 now. It should match the Pi's HDMI mode. The picture itself is still made at 640x480, so bigger isn't sharper."],
        ]),
    ]},

    {"part": "help", "title": "Cheat sheet: knobs", "blocks": [
        ("table", ["Control", "Real name", "MIDI CC", "Off at", "Range"], [
            ["{K1}", "Luma key", "16", "left", ""],
            ["{K2}", "Mix", "17", "middle", ""],
            ["{K3}", "Hue", "18", "middle", ""],
            ["{K4}", "Saturation", "19", "middle", ""],
            ["{K5}", "Brightness", "20", "middle", ""],
            ["{K6}", "Temporal filter mix", "21", "middle", ""],
            ["{K7}", "Temporal filter resonance", "22", "left", ""],
            ["{K8}", "Sharpen", "23", "left", ""],
            ["{F1}", "X displace", "120", "middle", "S ×2, M ×5, R ×10"],
            ["{F2}", "Y displace", "121", "middle", "S ×2, M ×5, R ×10"],
            ["{F3}", "Z displace", "122", "middle", "S ×2, M ×5, R ×10"],
            ["{F4}", "Rotate", "123", "middle", "S ×2, M ×5, R ×10"],
            ["{F5}", "Hue mod", "124", "down", "full, S ½, M ⅓, R ¼"],
            ["{F6}", "Hue offset", "125", "middle", "S ×2, M ×4, R ×8"],
            ["{F7}", "Hue LFO", "126", "middle", "S ×2, M ×4, R ×8"],
            ["{F8}", "Delay", "127", "down", "up to 2 seconds"],
        ]),
        ("h", "Where the knob points"),
        ("table", ["O'clock", "9", "10", "11", "12", "1", "2", "3"], [["MIDI value", "21", "35", "49", "64", "78", "92", "106"]]),
        ("p", "S, M and R next to sliders 1 to 7 are CC 32–38, 48–54 and 64–70."),
    ]},

    {"part": "help", "title": "Cheat sheet: buttons", "blocks": [
        ("controller", {"lit": ["LOW", "MID", "HIGH", "S8", "M8", "R8"]}, "The buttons that change modes are lit"),
        ("table", ["Button", "Does", "MIDI CC"], [
            ["{LOW}", "knobs set the push from low sounds", "43"],
            ["{MID}", "knobs set the push from middle sounds", "44"],
            ["{HIGH}", "knobs set the push from high sounds", "42"],
            ["{LOW} + {MID}", "knobs set how wild the **randomizer** is", "43 + 44"],
            ["{MID} + {HIGH}", "**randomizer** settings: {K1} speed, {K2} jump or slide, {K8} pattern, left is off", "44 + 42"],
            ["{LOW} + {HIGH}", "nothing special: the last one you lit wins. The same goes for all three", "43 + 42"],
            ["{S8}", "knobs set the push from bright parts of the camera", "39"],
            ["{M8}", "**looper**: on records, off plays the loop", "55"],
            ["{R8}", "ghost mode (feedforward)", "71"],
            ["{PLAY}", "fold left to right", "41"],
            ["{REC}", "fold top to bottom", "45"],
            ["{WRAP}", "magic door (toroid wrap)", "46"],
            ["{SET}", "flip brightness **and** make {K1} work on bright places", "60"],
            ["{MARKL}", "flip colour strength **and** mirror the edges", "61"],
            ["{MARKR}", "flip colour **and** crop a widescreen camera to fit", "62"],
            ["{CLEAR}", "clear the picture", "58"],
            ["{RESET}", "reset knobs, music, loop and randomizer. Lit buttons stay on", "59"],
        ]),
        ("tip", "THREE LAYERS", "**Knob or loop** says where a control is. The **randomizer** jumps around that spot. **Music and light** push on top."),
    ]},
]
