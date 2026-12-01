# CPU pitching decisions

fn_3_21768 seeds the pitch delay and pickoff decision. It indexes the pickoff threshold by pitcher character class and CPU difficulty. Practice can force pitches down the middle. fn_3_20FB0 picks a target from seven horizontal zones and may retry twice to vary the last target. fn_3_212A0 chooses the pitch type. It considers available team stars, the runners, outs and pitch count. In the late-inning branch the retail instructions compare addresses of team records.
