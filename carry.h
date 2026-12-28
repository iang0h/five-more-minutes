// The top midpoint is held in Rocky's mouth. Integrate a changing tangent
// down the sheet so only its free edge can lag behind his stride.
namespace carryRig {
struct Sheet {
 V bite;
 Basis axes;
 F phase, intensity, seconds;
 V point(F across,F depth,F layer=0){
  F u=depth/.182f;
  // Small bends keep the lower edge from striking the chin. The motion
  // is evaluated from absolute time, including for isolated previews.
  auto angle=[&](F v){
   F drag=intensity*.19f*cosf(2*phase-.9f-1.38f*v);
   return .37f+v*(drag+.058f*sinf(3.2f*seconds-1.2f*v)+.025f*across/.208f);
  };
  V p=bite+axes.k*across;
  for(int i=0;i<4;i++){
   F a=angle(u*(i+.5f)/4);
   p=p+axes(sinf(a),-cosf(a),0)*(depth*.25f);
  }
  F a=angle(u);
  return p+axes(cosf(a),sinf(a),0)*layer;
 }
};
Sheet pose(V neck,Basis head,F size,F phase,F intensity,F seconds){
 return {neck+head(.275,-.073,0)*size,head,phase,intensity,seconds};
}
void draw(Sheet paper){
 // Bend the foil, border and paper with the very same surface.
 auto panel=[&](F width,F height,F layer,int colour){
  for(int j=0;j<10;j++){
   F a=.091f-height+2*height*j/10,b=a+height*.2f;
   quad(paper.point(-width,b,layer),paper.point(width,b,layer),
        paper.point(width,a,layer),paper.point(-width,a,layer),colour);
  }
 };
 panel(.208,.091,0,red);
 panel(.2,.084,.001,gold);
 panel(.196,.08,.002,red);
 for(int i=-4;i<=4;i++)for(int j=-1;j<=1;j++){
  auto ring=[&](F a){return paper.point(.042f*i+.021f*cosf(a),.091f-.047f*j-.022f*sinf(a),.0035f);};
  V last=ring(0);
  for(int k=1;k<=12;k++){
   V next=ring(k*pi/6);
   rod(last,next,.0017,gold);
   last=next;
  }
 }
}
}
