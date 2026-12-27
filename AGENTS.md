# Make a small animated story

This is a teaching project. For an existing film edit, preserve its story and output contract unless the user requests a change. For a new film, work in a separate directory or branch, keep the original runnable and change the story as well as the visuals.

## The first ten minutes

1. Read README.md, docs/directors-notebook.md, titles.py and the relevant functions in film.cpp. Check for edits or running renders before writing.
2. Say in one sentence what the character wants. Choose one visible action that proves it. Name the frame numbers you will inspect.
3. Run `bash preview.sh 1548` to establish the baseline. Copy the result outside build/ before changing it. Use the matching frame for your chosen shot.
4. Change one idea. Render the same view. A silhouette, a paw relative to a plank, or an eye line is a useful comparison. A file size difference is not evidence of better acting.
5. Render a moving test with `bash render.sh 6 6` or the relevant shot number. Review the beginning, midpoint, end and actual action. Inspect neighbouring cuts where continuity matters.
6. Share the comparison, commands, limitations and the next useful decision. Never claim a render was watched if you only inspected stills.

## A new story from a blank page

Ask for any missing detail that materially affects the brief. Otherwise choose a working premise and disclose it. Write six beats before coding. A useful pattern is a familiar ritual, a disruption, a discovery, a repeated gesture, a role reversal and a quiet consequence. Give the audience time to infer the change.

Example prompt for a new project

> A boy and his grandmother mend a kite before the monsoon. Years later he repairs the same kite for her. Build an original 30-second story with three ten-second shots. Sketch six frames. Make the string tension visible in the wind, then animate a single test shot. Use a new model and setting. Show me where the first version fails and make one revision.

For a different duration, update scene selection, frame bounds, preview checks, titles, render ranges, audio length, finish.sh and verify.py together. Keep the frame clock consistent. Make new sound or use authorised audio. Keep supplied photos and credentials out of the published project.

## Delivery checks

- Use the user's requested frame rate at the source. Render motion at the target frequency. Do not duplicate poses or add noise just to pass a distinct-frame check.
- Keep foreground hands, paws and props in contact. Inspect the pickup around 40 and 190 seconds. Check for floating geometry, lighting pops, clipping and subtitle collisions.
- Confirm each shot contains 240 frames for this film. Use the explicit duration in finish.sh. Check the film with verify.py and listen around transitions.
- Include only intended files. Never publish a new project or upload private inputs without permission. Preserve unrelated changes and do not force-push.
