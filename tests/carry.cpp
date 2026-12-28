#define PICKUP_TEST
#include "../film.cpp"
#include <cassert>

int main(){
 int count=0;
 for(int shot:{5,8,9,10,20,22}){
  auto path=walk::shot(shot);
  F size=shot==5?.81f:path.scale;
  F minBend=10,maxBend=-10;
  for(int f=0;f<240;f++){
   F seconds=10*shot+f/24.f;
   F phase=path.speed?2*pi*path.frequency()*f/24:seconds*7;
   // Stress attachment with changing pitch, roll and a moving neck.
   V neck{F(path.body(f/24.)),.6f+.02f*cosf(phase),.01f};
   auto head=turn(.3f*sinf(seconds),.35f*cosf(seconds),.16f*sinf(phase));
   auto sheet=carryRig::pose(neck,head,size,phase,path.intensity,seconds);
   V error=sheet.point(0,0)-(neck+head(.275,-.073,0)*size);
   assert(error.dot(error)<1e-12f);
   for(float x:{-.208f,0.f,.208f}){
    V top=sheet.point(x,0),tip=sheet.point(x,.182f);
    V delta=tip-top;
    float length=sqrtf(delta.dot(delta));
    assert(length>.180f&&length<.18201f);
    float bend=delta.dot(head.i);
    minBend=min(bend,minBend);
    maxBend=max(bend,maxBend);
   }
   ++count;
  }
  assert(maxBend-minBend>.004f);
 }
 printf("%d samples passed for grip, edge travel and flex\n",count);
}
