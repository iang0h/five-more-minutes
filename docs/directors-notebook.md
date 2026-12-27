# Director’s notebook

[Back to the film](../README.md)

## Find the gesture before the software

Rocky can carry a red packet. The audience sees it as a joke the first time and a request the second time. Let the meaning change while the prop stays recognisable.

| Shots | Story beat | What to inspect |
| --- | --- | --- |
| 00–02 | The race | Height of the camera relative to Rocky’s eyes |
| 03–06 | The bargain | Ground, mouth, then the listener’s face |
| 07–11 | Time passes | The same gesture at a different size and light |
| 12–15 | Ian arrives first | Longer contact with the ground and more room around Rocky |
| 16–19 | Ian offers the packet | Hand position, paw contact and muzzle clearance |
| 20–23 | The reply | The pause before the walk resumes |

Each shot lasts ten seconds. Shot numbers start at zero. Frame 1548 is 64.5 seconds into the film, or 4.5 seconds into shot 06. Time inside a shot is the fractional part of seconds divided by ten.

## Keep a paw on one plank

![Rocky walking](walk.webp)

![Frame 3000 before and after the walk revision. At right, a bent rear hock and individual paw shadows replace the straight lower leg and single oval.](paw-study.jpg)

**Frame 3000, at 02:05.** On the left, the dark oval travels with the body. On the right, follow each small shadow. It stays over a plank during contact and shrinks and lightens as the paw lifts. Rocky takes his time on the way home.

### One cycle, four contacts

[Frigon’s review of mammalian locomotion](https://pmc.ncbi.nlm.nih.gov/articles/PMC5454475/) describes a common canine walk where the rear foot lands just before the front foot on that side. Try tapping a table with four fingers in this order. Right hind, right front, left hind, left front. The previous animation led with the forepaw on each side.

The animation in [gait.h](../gait.h) uses quarter-cycle spacing. The stance fraction is 56% on the outward walk and 69% on the return. These are artistic choices. [Canine gait research](https://pmc.ncbi.nlm.nih.gov/articles/PMC5015230/) explains how to measure stance time relative to a complete stride.

Each contact has a fixed position on the deck. During swing a smooth curve carries the foot to the next anchor. A separate arc lifts the toes. The elbow and wrist bend differently from the knee and hock. These are approximate joint poses, so inspect the silhouette as well as the numbers.

### Test before rendering

Run these commands from the repository root.

```bash
mkdir -p build
g++ -std=c++17 tests/gait.cpp -o build/check-gait
build/check-gait
bash preview.sh 3000
bash render.sh --shots 1 7 8 9 10 12 22
```

The [test](../tests/gait.cpp) checks all four paw positions across 1,680 frames. It checks footfall order, the number of supporting paws, and whether a foot moves between consecutive planted samples. A passing test cannot detect a poor camera angle or a mesh cutting through the deck. Scrub frames 2996–3011 in shot 12 and watch the near rear toes leave and return to the boards. For a faster comparison, run just `bash render.sh --shots 1 12`.

## Light the harbour, then the face

![The jetty](cover.jpg)

[Pixar in a Box on master lighting](https://en.khanacademy.org/computing/pixar/art-of-lighting/introduction-to-virtual-lighting/v/master-light) makes a useful distinction between a light setup for the location and adjustments within a shot. Start with the horizon colour and the direction of the sun. Look again at the face from the opposite side. If the eyes disappear, adjust the local contrast before brightening the entire sky.

In this renderer, sky and waves are procedural backgrounds. Houses and palms are meshes. The moving body casts an approximate projected shadow onto the jetty. Surface normals drive warm highlights, a depth comparison draws contours, and a final screen pass adds glow and grain. This is stylised shading with no ray tracing. Water reflections and the contact shadow are approximations.

## Three exercises

1. **Acting.** Change the pause in shot 06 by half a second. Keep the packet in the same place relative to the muzzle. Compare 24 frames on either side of the change.
2. **Composition.** Lower the camera in shot 01. Keep the feet visible and check whether the horizon cuts through the eyes.
3. **Colour.** Render shots 00 and 15 with identical light. Put the evening colour back. Decide which version makes the wait feel longer, and explain why.

For a review sheet run the following from the repository root after a full render.

```bash
ffmpeg -i build/Five-More-Minutes-1080p.mp4 -vf "select='eq(mod(n,240),120)',scale=320:180,tile=4x6" -frames:v 1 build/review.jpg
```

A contact sheet will reveal framing errors. It cannot prove that the dog moves naturally. Check motion at normal speed, then scrub the footfall and prop exchange frame by frame.

## A frame rate label can fool you

The earlier cut animated twelve poses per second and showed each twice. This version computes time from the integer frame index divided by 24. It renders a fresh pose, camera and lighting state at each step. Even then, the first full encode had 5,760 frames but only 5,758 different pictures. The dark ends of the eased fades collapsed to identical black frames in the codec.

The fix was to change the fade curve and render the two affected shots again. The verification script checks decoded frames, so it sees what survived compression. Distinct frames alone cannot prove good animation. A changing background could hide a frozen dog. Inspect a walking sequence as well.
