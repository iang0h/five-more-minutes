// Exercise the same pose function used by both sides of the cut.
#define PICKUP_TEST
#include "../film.cpp"
#include <cassert>

float length(V d){return sqrtf(d.dot(d));}
void checkLength(V a,V b,float expected){
 assert(fabs(length(a-b)-expected)<.00001f);
}
int main(){
 auto start=offer::at(160),last=start;
 auto rest=pickupPose({0,.005,0},1,{0,0,0},0,0,0,0,false);
 float clearance=10;
 for(int frame=3840;frame<4320;frame++){
  float time=frame/24.f;
  auto p=offer::at(time);
  checkLength(p.elbow,p.shoulder,.352);
  checkLength(p.elbow,p.wrist,.333);
  for(int h:{-1,1}){
   checkLength(p.ankle(h),start.ankle(h),0);
   checkLength(p.socket(h),p.knee(h),.458);
   checkLength(p.knee(h),p.ankle(h),.45);
  }
  clearance=min(clearance,length(p.wrist-p.knee(1)));
  assert(length(p.elbow-last.elbow)<.04);
  assert(length(p.wrist-last.wrist)<.04);
  if(time<173.22)checkLength(p.grip,p.paper+p.card(0,.091,-.144),0);
  for(float y:{-.091f,.091f})for(float z:{-.208f,.208f}){
   V corner=p.paper+p.card(0,y,z);
   assert(corner.y>=.00699f);
   // The pattern is symmetric. The two local axes reverse at the cut.
   if(time>=173.91)checkLength(corner,rest.centre+rest.card(0,-y,-z),0);
  }
  last=p;
 }
 printf("480 frames, minimum wrist to knee centre distance %.4f\n",clearance);
 assert(clearance>.15f);
}
