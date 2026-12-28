<p align="center"><img alt="Five More Minutes • Rocky on the jetty in Kota Kinabalu at sunset" width="100%" src="docs/cover.jpg"></p>

# Five More Minutes

A small dog figures out how to buy a longer walk with an empty red packet. Eleven years later, the packet changes hands.

**A four-minute animated film by Ian Goh** · Kota Kinabalu, Sabah · 1920 × 1080 · 24 fps

This started with a photo of Rocky carrying an ang pao. The exchange on the jetty is fictional. The easiest way to learn how the film works is to change one moment and see what happens.

**[Download the four-minute screening copy](https://raw.githubusercontent.com/iang0h/five-more-minutes/main/docs/screening.mp4)** · 360p · about 12 MB · sound on

[See all 24 shots](docs/shots.jpg) · [Start with your agent](AGENTS.md) · [Explore the shots](docs/directors-notebook.md) · [Read the renderer](film.cpp) · [Edit the story](titles.py)

## Give this to your coding agent

```text
Read AGENTS.md and docs/directors-notebook.md in this project.
Render frame 1548. Tell me what Rocky wants, using only what you see.
Make a second version where he hesitates before offering the packet.
Keep his feet on the jetty. Change his gaze first, then his head,
then the packet. Render the same frame and a ten-second comparison.
Show me both versions and explain which tiny movement made the difference.
Keep the original safe. Don't publish anything.
```

<table>
<tr><td><img src="docs/shot1.jpg" alt="Rocky in stride"></td><td><img src="docs/shot4.jpg" alt="Rocky picks up the red packet"></td><td><img src="docs/shot6.jpg" alt="The offer, seen from the front"></td></tr>
<tr><td><b>01 · Desire</b><br>Get to the last post.</td><td><b>04 · Discovery</b><br>Find a bargaining chip.</td><td><b>06 · The offer</b><br>Wait for an answer.</td></tr>
</table>

[See how Rocky answers with a glance](docs/directors-notebook.md#let-the-eyes-move-first) · [Compare the original and revised close-up](docs/portrait.jpg)

[Study both packet pickups](docs/directors-notebook.md#pass-the-packet-from-deck-to-mouth) · [See the three-frame comparison](docs/pickup.jpg)

[Animate the owner’s reach](docs/directors-notebook.md#let-the-owner-ask) · [Watch the hand release the packet](docs/reach.webp)

[Build the harbour reflections](docs/directors-notebook.md#give-them-a-boat-to-watch) · [Watch the boat come home](docs/harbour.webp)

[Keep the bite still while the paper bends](docs/directors-notebook.md#keep-the-bite-still-and-let-the-edge-follow) · [Watch the carry](docs/carry.webp)

## Draw one frame first

Use Bash, GCC with GNU C++17, Python 3.9+, FFmpeg and ffprobe with libx264 and libass. The captions use Playfair Display, DejaVu Serif and DejaVu Sans. Font substitution may change spacing. The tested environment is Linux with FFmpeg 7.1.6. No GPU, API keys or video generation service required.

```bash
git clone https://github.com/iang0h/five-more-minutes.git
cd five-more-minutes
bash preview.sh 1548
```

Open **build/frame-1548.png**. This is a clean frame without lettering. Pick any frame from 0 through 5759.

Run `bash check.sh` to test the paws, face, packet, owner and harbour without rendering the film. Each test compiles in a temporary directory.

## Make it move

<p align="center"><img src="docs/walk.webp" width="650" alt="Animated preview of Rocky walking across the slatted timber jetty"></p>

The loop above is a lightweight 12 fps preview. For the native 24 fps shot with captions, run the following.

```bash
bash render.sh 1 1
```

Open **build/shot1.mp4**. Scrub slowly. While a paw is planted, it should stay over the same plank even as the camera follows Rocky. See [how the stride works](docs/directors-notebook.md#keep-a-paw-on-one-plank).

## Render the full film

```bash
JOBS=4 bash render.sh
bash finish.sh
```

For the small shareable edition, run `bash finish.sh && bash screening.sh` after rendering all shots. The first command assembles a temporary MP4, verifies it and only then replaces the master. If a shot is missing or verification fails, the previous master stays in place. Keep a separate copy of any earlier cut you want to retain after a successful build.

The result of the full render is **build/Five-More-Minutes-1080p.mp4**. Leave a few GB free. Reduce JOBS to 1 on a small machine. To repair one shot, run `bash render.sh 6 6` and then `bash finish.sh`. Render every affected shot after a global change.

The final step copies the supplied soundtrack, checks its packet contents and timing, decodes the audio and verifies every frame for timing, resolution and repeated pictures. Run it again with `python3 verify.py build/Five-More-Minutes-1080p.mp4`.

## Under the hood

| To change | Start here | First test |
| --- | --- | --- |
| Paw contact and footfall order | [gait.h](gait.h) and [the gait test](tests/gait.cpp) | Shots 01 and 12 |
| Crouch and release | [offer.h](offer.h) and [its test](tests/offer.cpp) | Shots 16–17 |
| Carrying the packet | [carry.h](carry.h) and [its test](tests/carry.cpp) | Shots 05, 08–10, 20 and 22 |
| Picking up the packet | `pickupPose()` in [film.cpp](film.cpp) and [its test](tests/pickup.cpp) | Shots 03–04 and 18–19 |
| Timing the offer | [expression.h](expression.h) and [its test](tests/expression.cpp) | Shots 06 and 21 |
| Rocky’s ears and eyes | `dog()` in [film.cpp](film.cpp) | Shots 01 and 14 |
| Camera distance and timing | `frame()` | Shot 06 |
| Boat motion and reflections | [harbour.h](harbour.h) and [its test](tests/harbour.cpp) | Shots 00, 07, 15 and 23 |
| Houses and lanterns | `village()` | Shot 00 |
| Sky, water and sunset | `backdrop()`, `paint()`, `finish()` | Shots 00 and 15 |
| Dialogue and titles | [titles.py](titles.py) | Shot 03 |
| Music and sea ambience | [audio/harbour.m4a](audio/harbour.m4a) | Listen across 02:00 |

### Credits

Story and direction by Ian Goh with ChatGPT. Original instrumental score and harbour ambience generated with Sound. The visuals use a custom CPU rasterizer. [Anything, Anywhere](https://github.com/sarpstar/anything-anywhere) inspired the approach of drawing an animated film in code. This project uses its own characters, story, geometry and rendering code. No private reference photos are included.
