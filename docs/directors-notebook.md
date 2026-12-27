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

In [dog()](../film.cpp), a paw spends part of each cycle on the ground. During contact, the body advances by the same amount that the paw moves backwards relative to the body. The two movements cancel in the world. Only during swing does the paw lift, advance and settle.

A useful check is to freeze the camera, choose a nail on the deck and watch the gap between nail and paw. A tracking camera can hide sliding. Try changing the duty fraction while keeping the speed constant. The longer stance on the return walk should feel more deliberate.

The distinction between stance and swing comes from [published canine gait research](https://pmc.ncbi.nlm.nih.gov/articles/PMC5015230/). The timing here is artistic. It is not a measurement of Rocky. The model uses simplified joints and stylised fur. Its head, ears and tail follow different phases to keep the silhouette from moving as one rigid piece.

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
