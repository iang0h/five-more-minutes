// Exercise the production pose calculator without rasterising the harbour.
#define PICKUP_TEST
#include "../film.cpp"
#include <cassert>

static void nearPoint(V a,V b){
    V d=a-b;
    assert(d.dot(d)<1e-12f);
}
int main(){
    V root{0,.005,0};
    int count=0;
    for(float size:{.81f,1.f}){
        V edge=root+V{.64f*size,.002,0};
        for(int n=0;n<=240;++n){
            float lean=n/240.f;
            V neck=root+V{.29f+.126f*lean,.65f-.453f*lean,0}*size;
            auto deck=pickupPose(root,size,neck,.15f,-.21f*lean,.09f,lean,false);
            auto mouth=pickupPose(root,size,neck,.6f,.1f-.31f*lean,-.15f,lean,true);
            nearPoint(deck.centre+deck.card.j*.091f,edge);
            nearPoint(deck.card.i,Y);
            nearPoint(mouth.centre+mouth.card.j*.091f,mouth.bite);
            nearPoint(mouth.neck+mouth.head(.281f,-.073f,0)*size,mouth.bite);
            for(float a:{-.091f,.091f})for(float b:{-.208f,.208f}){
                V corner=mouth.centre+mouth.card(0,a,b);
                assert(corner.y>=root.y);
                if(n==240)nearPoint(corner,deck.centre+deck.card(0,a,b));
            }
            ++count;
        }
    }
    printf("%d paired poses across two ages. Both handoffs match at all four corners.\n",count);
}
