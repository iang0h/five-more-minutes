#pragma once
#include <algorithm>
#include <cmath>

namespace walk {
struct Paw {
    double x, rise, swing, toeAngle;
    bool planted;
};
struct Track {
    double start, speed, scale, intensity;
    double frequency() const { return intensity > .8 ? speed / (.54 * scale) : .68; }
    double stance() const { return intensity > .8 ? .56 : .69; }
    double body(double seconds) const { return start + speed * seconds; }

    // Time is local to the shot. Compute from a touchdown anchor so a
    // frame rendered on its own matches one drawn in a sequence.
    Paw sample(double seconds, int side, bool front) const {
        const double offset = (side > 0 ? .5 : 0.) + (front ? .25 : 0.);
        const double beats = seconds * frequency() - offset;
        const double contact = std::floor(beats);
        const double phase = beats - contact;
        const double stride = speed / frequency();
        const double plant = start + (front ? .23 : -.205) * scale
                              + (contact + offset + stance() * .5) * stride;
        const double u = std::clamp((phase - stance()) / (1. - stance()), 0., 1.);
        const double ease = u*u*u*(10. + u*(-15. + 6.*u));
        const double arc = 16.*u*u*(1.-u)*(1.-u);
        return {plant + stride * ease, (.043 + .053 * intensity) * arc * scale,
                arc, arc * (-.32 + .53 * u), phase <= stance()};
    }
};
inline Track shot(int scene) {
    switch(scene) {
        case 1:  return {-5, 1, .81, 1};
        case 7:  return {-4, .8, .81, 1};
        case 8:  return {-3.5, .7, .86, 1};
        case 9:  return {-3.5, .7, .93, 1};
        case 10: return {-3.5, .7, 1, 1};
        case 12: return {-2.1, .22, 1, .52};
        case 22: return {-1, .2, 1, .49};
        default: return {0, 0, 1, 0};
    }
}
}
