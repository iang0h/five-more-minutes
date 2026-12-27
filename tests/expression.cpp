#include "../expression.h"
#include <cassert>
#include <iostream>
int main() {
    int portraits=0, samples=0;
    for (int scene=0; scene<24; ++scene) {
        if (!acting::portrait(scene)) continue;
        ++portraits;
        int eyes=-1, head=-1, closures=0;
        bool closed=false;
        for (int frame=0; frame<240; ++frame) {
            auto q=acting::cue(scene,frame/24.f);
            for (float value : {q.glance,q.turn,q.nod,q.tilt,q.open,q.ears})
                assert(value>=0 && value<=1);
            if (eyes<0 && q.glance>.5f) eyes=frame;
            if (head<0 && q.turn>.5f) head=frame;
            if (!closed && q.open<.2f) ++closures;
            closed=q.open<.2f;
            ++samples;
        }
        assert(eyes>=0 && head>eyes && closures==2 && !closed);
        std::cout<<"Shot "<<scene<<" glance "<<eyes<<" turn "<<head
                 <<" blinks "<<closures<<"\n";
    }
    assert(portraits==4 && samples==960);
}
