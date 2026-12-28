#define PICKUP_TEST
#include "../film.cpp"
#include <cassert>

void closeTo(V a,V b){
 V delta=a-b;
 assert(delta.dot(delta)<.000001f);
}
int main(){
 int samples=0;
 for(int frame=0;frame<5760;frame++){
  int scene=frame/240;
  assert(bay::wide(scene)==(scene==0||scene==7||scene==15||scene==23));
  if(!bay::wide(scene))continue;
  float time=frame/24.f;
  for(int i=0;i<7;i++){
   float x=i*3-9,z=-6.6f+.32f*sinf(i*7);
   float height=bay::swell(x,z,time);
   assert(fabs(height)<=.03601f);
   assert(fabs(height-bay::swell(x,z,time+1.f/24))<.0026f);
  }
  if(scene==23){
   V boat=bay::crossing(time);
   assert(fabs(boat.y-bay::water-bay::swell(boat.x,boat.z,time))<.00001f);
   assert(boat.x>1.54f&&boat.x<=5.65f);
   assert(fabs(bay::crossing(time+1.f/24).x-boat.x+.41f/24)<.00001f);
  }
  ++samples;
 }
 // The waterline must project to the same pixel from either camera.
 eye={2,2,8};fw=(V{0,.55,0}-eye).unit();rt=fw.cross(Y).unit();
 up=rt.cross(fw);zoom=1545;
 V start=eye;
 for(int x=-9;x<=9;x++){
  V marker{float(x),bay::water,-4};
  V a=project(marker);
  bay::reflectCamera();
  closeTo(project(marker),a);
  bay::reflectCamera();
  closeTo(eye,start);
 }
 assert(samples==960);
 printf("%d wide frames, 19 waterline markers and 240 crossing positions checked\n",samples);
}
