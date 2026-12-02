# CPU pitching decisions

fn_3_21768 seeds the pitch delay and pickoff decision. It indexes the pickoff threshold by pitcher character class and CPU difficulty. Practice can force pitches down the middle. fn_3_20FB0 picks a target from seven horizontal zones and may retry twice to vary the last target. fn_3_212A0 chooses the pitch type. It considers available team stars, the runners, outs and pitch count. In the late-inning branch the retail instructions compare addresses of team records.

The CPU mound position picker uses the pitcher's class to select one of six weighted outcomes. Outcome 5 leaves the previous target in place. Outcomes 0–4 interpolate from the left bound in fifths of the total width. A forced middle pitch sets the target to zero. The first-frame path in fn_3_215AC inlines that picker. At frame 30 it begins approaching the target. It starts the pitch when the AI delay has expired and the batter's at-bat introduction has ended.

Both position selectors reproduce the original floating-point schedule with `right + -left` before division by five. The standalone picker must retain its own body. Wrapping it around the inline picker changes four register operands.
