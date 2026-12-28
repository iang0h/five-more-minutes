// Geometry and a reflected camera for the four wide views of the jetty.
namespace bay {
constexpr F water=-.57f;
bool wide(int s){return s==0||s==7||s==15||s==23;}
F swell(F x,F z,F seconds){
 return .022f*sinf(x*1.3f+z*.82f-seconds*1.5f)
       +.014f*sinf(z*2.4f-x*.63f+seconds*1.91f);
}
V crossing(F seconds){
 F x=5.65f-.41f*(seconds-230);
 return {x,water+swell(x,-4.4,seconds),-4.4};
}
void launch(V p,F scale,int hull,bool returning){
 // Build the gunwale and keel as separate curves. The bow faces left.
 Basis axes=turn(0,.032*sinf(p.x+1.67*t),.036*cosf(t*1.4+p.x));
 auto P=[&](F x,F y,F z){return p+axes(x,y,z)*scale;};
 auto line=[&](V a,V b,F radius,int colour){rod(a,b,radius*scale,colour);};
 for(int h:{-1,1}){
  for(int i=0;i<14;i++){
   auto section=[&](F f,F level){
    F beam=.29f*(1-powf(1-f,5))*(1-.22f*powf(f,6));
    F rise=.245f+.15f*powf(1-f,4)+.034f*f*f;
    return P(-1.12f+2.17f*f+.19f*(1-level),-.14f+(rise+.14f)*level,h*beam*(.54f+.46f*level));
   };
   F a=i/14.f,b=(i+1)/14.f;
   quad(section(a,0),section(b,0),section(b,1),section(a,1),hull);
   quad(section(a,.69),section(b,.69),section(b,.8),section(a,.8),0xffcc84);
   line(section(a,1),section(b,1),.019,0x432f37);
   quad(section(a,1),section(b,1),section(b,1)-axes.k*(h*.29f*scale),section(a,1)-axes.k*(h*.29f*scale),0x693f38);
  }
  for(int i=0;i<3;i++){
   F x=-.42f+i*.24f;
   quad(P(x,.29,h*.223),P(x+.22,.29,h*.223),P(x+.22,.62,h*.223),P(x,.62,h*.223),0xf8dfb6);
   quad(P(x+.023,.36,h*.226),P(x+.194,.36,h*.226),P(x+.194,.58,h*.226),P(x+.023,.58,h*.226),
        i==1||returning?0x1ffbf65:0x244758);
  }
  line(P(-.52,.64,h*.26),P(.41,.64,h*.26),.033,0x1d394b);
  line(P(.8,.25,h*.23),P(.8,.62,h*.23),.014,dark);
  line(P(.8,.62,h*.23),P(.37,.62,h*.23),.008,dark);
  for(F x:{-.6f,.44f}){
   V centre=P(x,.178,h*.302);
   for(int j=0;j<12;j++){
    auto rim=[&](F f){return centre+axes(.074*cosf(f),.074*sinf(f),0)*scale;};
    line(rim(j*pi/6),rim((j+1)*pi/6),.021,0x232534);
   }
  }
 }
 for(F x:{-.42f,.28f})
  quad(P(x,.28,-.22),P(x,.28,.22),P(x,.64,.22),P(x,.64,-.22),0xe6c290);
 quad(P(-.51,.64,-.26),P(-.51,.64,.26),P(.41,.64,.26),P(.41,.64,-.26),0x34516a);
 line(P(.09,.64,0),P(.09,1.16,0),.017,dark);
 line(P(.09,1.1,0),P(.86,.48,0),.006,dark);
 egg(P(.09,1.175,0),V{.035,.041,.035}*scale,0x1ffe6aa,{},6);
 if(returning){
  line(P(.52,.24,0),P(.79,1.04,0),.018,dark);
  quad(P(.78,1.02,0),P(1.14,1+.036*sinf(5*t),.06),P(.88,.91,.03),P(.75,.91,0),0xe34029);
  for(int n=0;n<5;n++){
   V c=P(.46+.085*n,.34,0);
   egg(c,V{.08,.089,.112}*scale,n%2?0xe07636:0xfcb451,axes,7);
  }
 }
}
void fleet(int shot){
 for(int i=0;i<7;i++){
  if(shot==23&&(i==4||i==5))continue;
  F x=i*3-9,z=-6.6f+.32f*sinf(i*7);
  launch({x,water+swell(x,z,t),z},.61f+.083f*(i%3),i%2?0x20556a:0xa13d31,false);
 }
 if(shot==23)launch(crossing(t),1.08,0x197374,true);
 // Add supports along the near edge so the boards have weight in reflection.
 for(int i=-4;i<=4;i++){
  V post{2.04f*i,-.43,1.14};
  box(post,{.087,.4,.087},0x573d3b);
  box(post+Y*.155,{.099,.023,.099},0x94604a);
  rod(post+Y*.015,post+X*.34+Y*.27,.045,0x61403a);
 }
}
void reflectCamera(){
 eye.y=2*water-eye.y;
 fw.y=-fw.y;up.y=-up.y;rt.y=-rt.y;
}
Pix reflection[N];
void resolve(int shot){
 V solar=project(eye+sun*100);
 V deep=C(0x146578,0x122b48,night),warm=C(0xffdda0,0xff9666,night);
 V boat=crossing(t);
 for(int y=0;y<H;y++){
  V ray=fw+up*((H/2-y)/zoom);
  if(ray.y>=-.001)continue;
  F d=(water-eye.y)/ray.y;
  if(d>85)continue;
  V middle=eye+ray*d,step=rt*(d/zoom);
  for(int x=0;x<W;x++){
   Pix &px=buf[y*W+x];
   if(px.z<d)continue;
   V q=middle+step*(x-W/2);
   F longWave=swell(q.x,q.z,t)*23;
   F ripple=sinf(q.z*14+q.x*2.1f+longWave*3-t*3.2f)
            +.53f*sinf(q.z*29-q.x*3.9f+t*4.6f+longWave);
   F rough=.58f*ripple+longWave;
   int sx=clamp(int(x+4*rough+2*ripple),0,W-1);
   int sy=clamp(int(y+15*rough+8*ripple),0,H-1);
   Pix mirror=reflection[sy*W+sx];
   V c=mix(deep,px.c,.42f)+V{8,15,15}*rough;
   if(mirror.z<250&&mirror.z>d-.35f){
    F amount=.39f+.16f*rough;
    if(mirror.c.x>231&&mirror.c.y>138)amount=.85;
    c=mix(c,mirror.c,amount);
   }
   F lateral=(x-solar.x)/zoom+.036f*longWave;
   F sparkle=1/(1+62*lateral*lateral);
   c=mix(c,warm,sparkle*(.18f+.7f*S((rough-.48f)*2.7f)));
   if(shot==23){
    F tail=q.x-boat.x,side=fabs(q.z-boat.z);
    F wake=S((tail+.6f)*2)*S((3.5f-tail)*.45f)
        *S(1-fabs(side-.3f-.19f*tail+.046f*ripple)*8);
    c=mix(c,V{173,211,201},wake*(.38f+.16f*ripple));
   }
   px={d,c};
  }
 }
}
}
