#pragma once
#include <algorithm>
namespace acting {
struct Cue {
    float glance, turn, nod, tilt, open, ears;
};
inline bool portrait(int scene) {
    return scene==6 || scene==11 || scene==14 || scene==21;
}
inline Cue cue(int scene, float t) {
    // Local seconds. Young Rocky expects a yes. Older Rocky weighs the request.
    float start=scene==6 ? 2.15f : scene==11 ? 1.4f : scene==14 ? 1.15f : 4.25f;
    float tempo=scene==6 ? .7f : scene==11 ? .9f : 1.25f;
    float end=scene==14 ? 4.8f : 7.6f;
    auto step=[&](float a, float length) {
        float u=std::clamp((t-a)/length,0.f,1.f);
        return u*u*(3-2*u);
    };
    auto blink=[&](float a) {
        return step(a,.084f)-step(a+.105f,.158f);
    };
    float glance=step(start,.12f)-step(end,.21f);
    float turn=step(start+.14f,tempo)-step(end+.21f,tempo);
    float nod=step(start+.23f,tempo)-step(end+.12f,tempo);
    float tilt=step(start+.46f,tempo)-step(end-.76f,tempo);
    float ears=step(start+.22f,.27f)-step(start+.51f,.55f);
    return {glance,turn,nod,tilt,1-blink(start-.51f)-blink(end+.08f),ears};
}
}
