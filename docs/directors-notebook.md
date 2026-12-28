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

## Let the eyes move first

![Frame 1548 before and after. At right, Rocky raises his gaze and tips the packet with his head.](portrait.jpg)

The first offer is a cheeky request. The second is an answer. Keep the prop the same and change how long the dog takes to look up. In shot 06 the gaze crosses halfway at local frame 54, the turn at 64. In shot 21 those moments come at 104 and 121. Both shots run at 24 fps.

![A short preview of the glance, head tilt and packet following the muzzle](offer.webp)

### Three small changes

1. **Gaze.** [A study of dogs’ eye and inner brow movements](https://pmc.ncbi.nlm.nih.gov/articles/PMC7925631/) reports an association between the two. We move the inner end of the brow as the iris rises. The audience supplies the meaning. The chosen timing is fictional.
2. **Silhouette.** [Disney Animation’s look development overview](https://www.disneyanimation.com/process/look-development/) describes using guide curves to shape hair. Our small renderer uses tapered strips along quadratic curves around the ears, cheeks and crown. Stable roots prevent the tufts jumping between frames. The carry shots now share these details with the four portraits.
3. **Contact.** The packet used to rotate independently of the head tilt. In the three carrying portraits, the top midpoint now follows a point at the mouth. Subtract the card’s half-height along its own up axis to get its centre. Tilting the head turns both the card and the point together.

### Give your agent one timing edit

> Change the young dog’s glance in expression.h from 2.15 to 2.65 seconds. Keep the return offer unchanged. Compare frames 1494 and 1506 with the originals, then restore the published timing. Explain what the pause changes without adding captions.

Run the following at the repository root. The test samples 960 poses and checks that the eyes lead the head, that each portrait has two full blinks and that the controls stay in range. It cannot tell you whether the expression feels right.

```bash
mkdir -p build
g++ -std=c++17 tests/expression.cpp -o build/check-face
build/check-face
bash preview.sh 1548
bash render.sh --shots 6 11 14 21
```

## Keep the bite still and let the edge follow

![Three frames of the walk from shot 09, with the earlier version above and the revised grip and fringe below.](carry.jpg)

**Frames 2275, 2280 and 2285.** Look at the gold border just under the nose, then follow a bottom corner. The old packet moved from its centre. Its top edge could cut into the muzzle. In the new version Rocky grips one point and the paper bends beneath it.

![Rocky carrying the packet on the jetty, shown at 12 fps for a lightweight preview.](carry.webp)

[Anthony Wong’s pendulum lesson at Animation Mentor](https://www.animationmentor.com/blog/tutorial-overlap-pendulum-motion-animation/) shows how motion travels from a moving support to the free end of a chain. For the paper, the support is the bite. The ear fringe follows the same principle.

1. **Fix the top.** [carry.h](../carry.h) places the centre of the top edge in head coordinates. Moving the head carries that point through yaw, pitch and roll.
2. **Delay the bottom.** Walk down the sheet in four short steps. Each step follows a slightly later part of the stride cycle. Scale the bend by distance from the bite. Use those same points for the foil so the pattern stays on the paper.
3. **Keep each frame independent.** Calculate the bend from the stride phase and film clock. Rendering frame 2280 in isolation needs no previous frame. The ear tips trail their roots by a smaller, separate movement.

The flexible sheet appears in shots 05, 08, 09, 10, 20 and 22. Portraits, pickups and the owner's hand use the rigid version for close contact. This is an animated bend with no paper collision simulation.

```bash
bash check.sh
bash preview.sh 2280
bash render.sh --shots 5 8 9 10 20 22
```

[The carry test](../tests/carry.cpp) samples all six timelines with a moving test head. It checks that the bite stays fixed, the sheet keeps its length within tolerance and the lower edge flexes. It cannot judge whether the movement reads well.

**Try a change.** In a separate copy, replace the delay term `1.38f*v` in carry.h with zero. Render shot 09 again. Compare the frames above and watch the lower edge when Rocky changes from rising to falling. Restore the original value before building the full film.

## Let the owner ask

![At frames 4080, 4162 and 4204 the old arm stays extended above the jetty. Below, the owner crouches, lets go and pauses.](reach.jpg)

**Watch the hand after it opens.** For eleven years Rocky has been the one asking for more time. When the owner offers the packet back, we need to see his empty hand pull away. The old cut skipped the release. Now both characters lower their heads and Rocky has a moment to decide.

![The owner bends down, opens his fingers and leaves the packet on the boards.](reach.webp)

### Work backwards from the paper

[Unity’s two-bone IK guide](https://docs.unity3d.com/Packages/com.unity.animation.rigging@1.2/manual/constraints/TwoBoneIKConstraint.html) separates a target for the end of a limb from a hint for the joint in the middle. We applied that idea in [offer.h](../offer.h) with a little geometry. No engine is required.

1. **Pick the landing place.** Use the packet from the next shot. Work backwards from its far edge to the pinch point and then to the wrist. Open the fingers just before the short drop. Keep the packet still while the hand withdraws.
2. **Give the elbow somewhere to go.** Imagine a sphere around the shoulder with the radius of the upper arm, and another around the wrist with the radius of the forearm. Their intersection is a circle. Project the bend hint onto that circle’s plane to choose an elbow position. If the wrist is out of reach, move the body closer.
3. **Check the silhouette.** In an early test the wrist passed through the knee. Sweeping the hand towards the camera kept the paper readable. Both shots use absolute film time so the crouch continues across the cut at 02:50.

Run from the project root.

```bash
mkdir -p build
g++ -std=c++17 tests/offer.cpp -o build/check-offer
build/check-offer
bash preview.sh 4162
bash render.sh --shots 16 17
```

[The test](../tests/offer.cpp) samples 480 frames. It checks the reaching arm and both leg lengths, planted ankles, grip position, wrist clearance at the knee and the packet corners against the next shot. It cannot detect every mesh intersection. The fingers are stylised and the paper stays rigid.

**Try a timing change.** In a separate copy, move the start of the rise from 174.3 to 175.3 seconds. Keep the end time fixed. Compare frame 4224 and the return to standing. Does the longer pause give Rocky room to answer, or does the owner stand up too quickly?

## Pass the packet from deck to mouth

![Rocky's second pickup in three steps. The upper row shows the old gap under his muzzle. The lower row shows the edge following his mouth.](pickup.jpg)

**Frames 4560, 4591 and 4613.** Read each row from left to right. In the earlier cut above, look at the space between Rocky’s nose and the paper. In the revision below, follow the middle of the edge nearest him. The same move takes three seconds when he’s young and five when he’s eleven.

[Blender’s Child Of constraint](https://docs.blender.org/manual/en/latest/animation/constraints/relationship/child_of.html) lets an animator change which object controls a prop while keeping an offset. We used that idea in [pickupPose](../film.cpp). The trick is to choose a point both objects can agree on.

1. Lay the packet flat. Hold its near edge still while the dog approaches. Bring the mouth to that edge.
2. At the cut, switch control to the mouth. The four corners should have the same world positions on either side of the switch, even when the camera moves.
3. As the muzzle rises, rotate the paper about that edge. Subtract half the paper height along its local up axis to locate its centre. Wait until the lower corners have clearance before following the head’s sideways tilt.

Run these commands from the repository root. [The test](../tests/pickup.cpp) samples 482 pairs of poses at two body sizes. It checks the fixed edge, mouth attachment, corner heights and the moment control changes. The paper is rigid. The test cannot detect fur clipping or judge the timing.

```bash
mkdir -p build
g++ -std=c++17 tests/pickup.cpp -o build/check-pickup
build/check-pickup
bash preview.sh 4591
bash render.sh --shots 3 4 18 19
```

**Try one change.** In a separate copy, change the lift interval in shot 19 from 190–195 to 190–193. Compare frames 4591 and 4613. Does the older dog still seem to be deciding? Check frames 959–960 and 4559–4560 for a jump at each cut.

## Light the harbour, then the face

![The jetty](cover.jpg)

[Pixar in a Box on master lighting](https://en.khanacademy.org/computing/pixar/art-of-lighting/introduction-to-virtual-lighting/v/master-light) makes a useful distinction between a light setup for the location and adjustments within a shot. Start with the horizon colour and the direction of the sun. Look again at the face from the opposite side. If the eyes disappear, adjust the local contrast before brightening the entire sky.

In this renderer, sky and waves are procedural backgrounds. Houses and palms are meshes. The moving body casts an approximate projected shadow onto the jetty. Surface normals drive warm highlights, a depth comparison draws contours, and a final screen pass adds glow and grain. This is stylised shading with no ray tracing. Water reflections and the contact shadow are approximations.

## Give them a boat to watch

![A lit fishing boat comes in from the right while Rocky and his owner turn towards it.](harbour.webp)

At 03:51 the last line says they stayed for the boats. Watch Rocky first, then the owner. Their heads turn a little apart in time. The rising camera reveals the cabin above the rope just as their attention moves out across the water.

The [Sabah Tourism Board’s account of Kota Kinabalu’s waterfront](https://sabahtourism.com/article/what-to-do-in-kota-kinabalu-and-tunku-abdul-rahman-national-park/) describes watching fishing boats bring back their catch. That gave us a local action for the last shot. The jetty, fleet and route are invented.

![Earlier frames on the left and revised frames on the right. Above, the walk at frame 1800. Below, the closing view at frame 5640.](harbour.jpg)

### Make one light touch two surfaces

A lit window is easy to draw. Its reflection has to stay under the boat as both the camera and the hull move. [GPU Gems, chapter 1](https://developer.nvidia.com/gpugems/gpugems/part-i-natural-effects/chapter-1-effective-water-simulation-physical-models) separates slow surface motion from smaller ripples. We adapted that distinction in [harbour.h](../harbour.h).

1. **Move the hull.** Sample two travelling waves at the boat’s position and film time. Use the same function for the moored boats. They rise by different amounts because they occupy different points on the water.
2. **Reflect the camera.** Mirror its height and axes across the water plane, then draw the village and boats again. A marker at water level should project to the same pixel in both views. This catches an inverted image or a wrong plane height.
3. **Break up the light.** For each visible water pixel, intersect its viewing ray with the plane. Sample the reflected image nearby using the swell and shorter waves at that location. Keep some of the blue underneath. Let bright windows contribute more colour than dark hulls.

Only shots 00, 07, 15 and 23 pay for this extra pass. It reflects the set and vessels, excluding the characters. The wake is a moving pattern and the water geometry stays flat. The other shots retain the simpler background.

Run these from the project root. [The test](../tests/harbour.cpp) checks the wave bounds and motion, boat travel and alignment of 19 waterline markers. Inspect the actual pictures too. A correct projection can still hide the boat behind the rail.

```bash
mkdir -p build
g++ -std=c++17 tests/harbour.cpp -o build/check-harbour
build/check-harbour
bash preview.sh 5640
bash render.sh --shots 0 7 15 23
```

**Try a camera edit.** In a separate copy, hold the elevation in case 23 of film.cpp at 0.12 radians. Compare frames 5600, 5640 and 5664 with the published version. When can you first see the cabin windows clearly? Restore the original camera before rebuilding the full film.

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


### Verify the sound and picture together

The [FFprobe manual](https://ffmpeg.org/ffprobe.html#Main-options) explains how to inspect packets and hash their contents. [verify.py](../verify.py) checks the original video timestamps before a decoder can round them. It sorts presentation times because compressed frames can arrive out of order. Frame number *n* must appear at exactly *n* / 24 seconds.

A replacement track can be exactly four minutes long. The verifier compares the audio packet hashes, times and durations against the project’s [original soundtrack](../audio/harbour.m4a), then decodes the audio. Use this test on the full master. The small screening copy deliberately re-encodes the audio.

Run the tests and assembly from the repository root after rendering all shots.

```bash
bash check.sh
bash finish.sh
bash screening.sh
```

Check the gestures in the [24-shot contact sheet](shots.jpg). Each row shows four consecutive shots, read from left to right. The sheet samples five seconds into each shot. Watch the actual cut to judge timing.
