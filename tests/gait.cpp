// Build with g++ -std=c++17 tests/gait.cpp -o build/check-gait
#include "../gait.h"
#include <cassert>
#include <iostream>

int main() {
    int samples=0, pairs=0, steps=0;
    for (int scene : {1,7,8,9,10,12,22}) {
        const auto track=walk::shot(scene);
        int last=-1;
        for (int f=0; f<240; f++) {
            int support=0;
            for (int leg=0; leg<4; leg++) {
                // Near hind, near front, far hind, far front.
                auto at=[&](int n) {
                    return track.sample(n/24.,leg<2 ? -1 : 1,leg%2);
                };
                auto prev=at(f-1), p=at(f);
                ++samples;
                assert(std::isfinite(p.x) && p.rise>=0);
                if (!p.planted) {
                    assert(p.rise>0);
                    continue;
                }
                support++;
                assert(p.rise==0 && p.toeAngle==0);
                if (prev.planted) {
                    assert(p.x==prev.x);
                    ++pairs;
                } else {
                    if (last!=-1) assert(leg==(last+1)%4);
                    last=leg;
                    ++steps;
                }
            }
            assert(support==2 || support==3);
        }
    }
    std::cout << samples << " paw samples, " << pairs
              << " stationary stance pairs, " << steps << " touchdowns\n";
}
