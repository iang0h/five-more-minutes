#include "expression.h"
#include "gait.h"
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
using F=float;
const int W=1920,H=1080,N=W*H;
const F pi=3.14159265;
F sat(F a){return clamp(a,0.f,1.f);}
F S(F a){a=sat(a);return a*a*(3-2*a);}
F t,u,T,night,light,zoom;
F ramp(F a,F b){return S((t-a)/(b-a));}
struct V{
 F x,y,z;
 V operator+(V b)const{return{x+b.x,y+b.y,z+b.z};}
 V operator-(V b)const{return{x-b.x,y-b.y,z-b.z};}
 V operator*(F k)const{return{x*k,y*k,z*k};}
 F dot(V b)const{return x*b.x+y*b.y+z*b.z;}
 V cross(V b)const{return{y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
 V unit()const{return *this*(1/sqrtf(dot(*this)+1e-15));}
};
V X{1,0,0},Y{0,1,0},Z{0,0,1};
V rgb(int c){return{F(c>>16&255),F(c>>8&255),F(c&255)};}
V mix(V a,V b,F f){return a+(b-a)*f;}
V C(int a,int b,F f){return mix(rgb(a),rgb(b),f);}
V eye,fw,rt,up,sun;
 // Project the moving mesh onto the boards. Coverage is combined before darkening.
 unsigned char shadow[N];
 bool casting=false;
 V onDeck(V p){return {p.x-p.y*.57f,.001f,p.z+p.y*1.23f};}
struct Pix{F z;V c;};
Pix mainView[N],*buf=mainView;unsigned char out[N*3];
unsigned seed;
F rnd(){seed=1664525*seed+1013904223;return (seed>>8)/16777216.f;}
V project(V p){if(casting)p=onDeck(p);p=p-eye;F z=p.dot(fw);return{W/2+zoom*p.dot(rt)/z,H/2-zoom*p.dot(up)/z,z};}
void tri(V a,V b,V c,V col){
 if(min({a.z,b.z,c.z})<.05)return;
 int x0=max(0,int(min({a.x,b.x,c.x}))),x1=min(W-1,int(max({a.x,b.x,c.x})));
 int y0=max(0,int(min({a.y,b.y,c.y}))),y1=min(H-1,int(max({a.y,b.y,c.y})));
 if(x0>x1||y0>y1)return;
 V p=b-a,q=c-a;F det=p.x*q.y-p.y*q.x;if(abs(det)<.01)return;
 F ix=q.y/det,iy=-q.x/det,jx=-p.y/det,jy=p.x/det;
 for(int y=y0;y<=y1;y++){
 F i=(x0-a.x)*ix+(y-a.y)*iy,j=(x0-a.x)*jx+(y-a.y)*jy;
 for(int x=x0;x<=x1;x++,i+=ix,j+=jx)if(i>=-.0002&&j>=-.0002&&i+j<=1.0002){
 if(casting){shadow[y*W+x]=1;continue;} Pix &r=buf[y*W+x];F z=a.z+p.z*i+q.z*j;if(z<r.z)r={z,col};
 }}
}
V paint(int c,V n,F z){
 if(c&0x1000000)return rgb(c);
 F d=n.dot(sun),f=.67+.15*n.y+.16*d+(d>0?.14:0);
 V a=rgb(c)*f+V{13,17,34}*(1-sat(d))+V{60,29,0}*sat(d);
 a=mix(a,a*.61+V{8,14,35},night);
 return mix(a,C(0xffc495,0x665985,night),sat((z-6)*.014)*.68);
}
void quad(V a,V b,V c,V d,int col){
 V n=(b-a).cross(d-a).unit();if(n.dot(eye-a)<0)n=n*(-1);
 a=project(a);b=project(b);c=project(c);d=project(d);
 V k=paint(col,n,a.z);tri(a,b,c,k);tri(a,c,d,k);
}
void box(V p,V r,int c){
 V a=p-r,b=p+r;
 if((p-eye).dot(fw)<-max({r.x,r.y,r.z})*2)return;
 V i=X*(2*r.x),j=Y*(2*r.y),k=Z*(2*r.z);
 quad(a,a+i,a+i+j,a+j,c);quad(b,b-i,b-i-j,b-j,c);
 quad(a,a+j,a+j+k,a+k,c);quad(b,b-j,b-j-k,b-k,c);
 quad(a,a+k,a+k+i,a+i,c);quad(b,b-k,b-k-i,b-i,c);
}
void rod(V a,V b,F r,int c,F end=-1){
 V v=(b-a).unit(),i=v.cross(abs(v.y)>.85?X:Y).unit(),j=v.cross(i);if(end<0)end=r;
 V prev=i;
 for(int k=1;k<=7;k++){F h=k*2*pi/7;V w=i*cosf(h)+j*sinf(h);quad(a+prev*r,a+w*r,b+w*end,b+prev*end,c);prev=w;}
}
struct Basis{V i=X,j=Y,k=Z;
 V operator()(F x,F y,F z){return i*x+j*y+k*z;}
};
Basis turn(F yaw,F pitch,F roll=0){
 V a=X*cosf(yaw)+Z*sinf(yaw),b=Z*cosf(yaw)-X*sinf(yaw),h=Y*cosf(pitch)-a*sinf(pitch);
 return{a*cosf(pitch)+Y*sinf(pitch),h*cosf(roll)+b*sinf(roll),b*cosf(roll)-h*sinf(roll)};
}
void egg(V p,V r,int c,Basis m={},int l=12){
 V a=project(p);if(a.z<.01)return;
 F rad=zoom*max({r.x,r.y,r.z})/a.z;if(a.x< -rad*2||a.x>W+rad*2||a.y< -rad*2||a.y>H+rad*2)return;
 V prev[50]{},last{},old{};
 for(int i=0;i<=l;i++){
 F h=pi*(F(i)/l-.5),s=sinf(h),v=cosf(h);
 for(int j=0;j<=2*l;j++){
 F g=j*pi/l,x=v*cosf(g),z=v*sinf(g);
 V k=project(p+m(x*r.x,s*r.y,z*r.z));
 if(i&&j){
 F f=g-pi/(2*l),b=h-pi/(2*l);
 V n=m(cosf(f)*cosf(b)/r.x,sinf(b)/r.y,sinf(f)*cosf(b)/r.z).unit();
 V col=paint(c,n,a.z);
 if(n.dot(fw)>-.31&&n.dot(sun)>.08&&a.z<7)col=col+V{71,48,24};
 tri(old,prev[j],k,col);tri(old,k,last,col);}
 old=prev[j];prev[j]=k;last=k;
 }}
}
F noise[512][512];
F val(F x,F y){int i=floorf(x),j=floorf(y);F a=S(x-i),b=S(y-j);auto q=[&](int k){return noise[k&511][i&511]*(1-a)+noise[k&511][(i+1)&511]*a;};return q(j)*(1-b)+q(j+1)*b;}
V sky[H][W];
void atmosphere(){
 seed=301;for(auto &a:noise)for(F &b:a)b=rnd();
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
 F a=x*.0031,b=y*.006,k=0;
 for(F s=1;s<100;s*=2)k+=val(a*s,b*s)/powf(s,.86);
 sky[y][x]={k,val(x*.12,y*.52),val(x*.023,y*.13)};
 }}
void backdrop(){
 V sp=project(eye+sun*100); if(sp.z<.1)sp.x=-5000;
 for(int y=0;y<H;y++){
 F wave=.14*sinf(y*.39+t*2);F h=(H/2-y)/zoom*up.y+fw.y;
 V top=C(0x377cb1,0x182447,night),bot=C(0xffbd75,0xc47480,night);
 V base=mix(bot,top,sat(h*2.6));
 V cloud=C(0xfff6d6,0xae8096,night),gray=C(0xd68483,0x534972,night);
 for(int x=0;x<W;x++){
 V a=sky[y][(x+int(t*1.3))%W],c=base;
 F dx=(x-sp.x)/zoom,dy=(y-sp.y)/zoom,r=dx*dx+dy*dy;
 if(h>0){
 F k=a.x+.09*sinf(h*35)-1.12;
 c=mix(c,mix(cloud,gray,S(k*7)),S(k*60));
 c=c+V{152,80,32}*((1-night)*.016/(.016+r));
 if(r<.0021){
  if(int(t/10)==23||int(t/10)==15)c=mix(c,C(0xfffee1,0xff9864,night),1-S((night-.85f)/.107f));
  else if(night<.91)c=C(0xfffee1,0xff9864,night);
 }
 }else{
 F b=sky[y][(x+int(t*13))%W].y*.23+a.z*.5+wave;
 c=C(0x228797,0x1d3b59,night)*(.64+b);
 F f=1/(1+dx*dx*62);
 c=mix(c,bot,f*(.3+.4*b));
 if(b+f*.43>1.01)c=C(0xffe49a,0xf79364,night);
 }
 buf[y*W+x]={500,c};
 }}
}
void finish(){
 V halo=project(eye+sun*100);if(halo.z<.12)halo.x=-5000;F fade=min(sat(t/1.4),sat((240-t)/3.0));
 for(int y=0;y<H;y++)for(int x=0;x<W;x++){
 int i=y*W+x;Pix a=buf[i];V c=a.c;
 if(a.z<90&&x>0&&y>0&&x<W-1&&y<H-1){
 F z=max({buf[i-1].z,buf[i+1].z,buf[i-W].z,buf[i+W].z});
 if(z>a.z*1.018+.007)c=mix(c,V{38,27,49},.77);
 }
 F k=(x-W/2)*.00069,h=(y-H/2)*.00115;
 F f=fade*(1.085-.32*(k*k+h*h));
 F dx=(x-halo.x)*.0014,dy=(y-halo.y)*.0014;
 F glow=(1-night)*.084/(.084+dx*dx+dy*dy);
 c=c+V{70,36,16}*glow;
 if(a.z<8&&c.x>170)c=c+V{17,10,3}*sat((c.x-170)*.015);
 F grain=(noise[y&511][x&511]-.5)*8+(sky[y][x].z-.5)*6;
 out[3*i]=clamp((c.x+grain)*f,0.f,255.f);out[3*i+1]=clamp((c.y+grain)*f,0.f,255.f);out[3*i+2]=clamp((c.z+grain)*f,0.f,255.f);
 }}
int white=0xfff3db,fur=0xefd6b3,dark=0x282033,red=0xd72e23,gold=0xffbb45;
void packet(V p,Basis m){
 auto P=[&](F a,F b){return p+m(0,b,a);};
 auto Q=[&](F w,F h,int c,F d){V a=m.i*d;quad(P(-w,-h)+a,P(w,-h)+a,P(w,h)+a,P(-w,h)+a,c);};
 Q(.208,.091,red,0);Q(.2,.084,gold,.001);Q(.196,.08,red,.002);
 for(int i=-4;i<=4;i++)for(int j=-1;j<=1;j++){
 V a=P(i*.042,j*.047)+m.i*.003;V last=a+m.k*.021;
 for(int k=1;k<=8;k++){F f=k*pi/4;V b=a+m(0,.022*sinf(f),.021*cosf(f));rod(last,b,.0017,gold);last=b;}
 }
}
// One anchor for shots 3/4 and 18/19. The paper stays full size as Rocky ages.
struct Pickup {
 V neck, bite, centre;
 Basis head, card;
};
Pickup pickupPose(V root,F size,V neck,F yaw,F pitch,F roll,F lean,bool carrying){
 const V lip{.281,-.073,0};
 const V edge=root+V{.64f*size,.002,0};
 F settle=lean*lean;
 yaw*=1-settle;
 pitch+=(-.595f-pitch)*settle;
 roll*=1-settle;
 Basis head=turn(yaw,pitch,roll);
 V offset=head(lip.x,lip.y,lip.z)*size;
 neck=mix(neck,edge-offset,settle*lean);
 // Keep the mouth above the boards through the last part of the lean.
 neck.y=max(neck.y,edge.y+.24f*size*(1-lean)-offset.y);
 V bite=neck+offset;
 // Pivot around the near edge. Delay sideways tilt until both corners clear.
 V pivot=carrying?bite:edge;
 F lift=max(0.f,pivot.y-edge.y);
 F hang=S(lift/.34f);
 F tilt=pi*.5f+(pitch+.37f-pi*.5f)*hang;
 Basis card=turn(carrying?yaw:0,tilt,roll*S((lift-.19f)/.13f));
 return{neck,bite,pivot-card.j*.091f,head,card};
}
// A pad casts a short contact shadow that fades as the toes lift.
void footShade(V centre,F size,F swing) {
 if(casting)return;
 F radius=size*(1-.33*swing);
 V c{centre.x+.009f*size,-.0007f,centre.z};
 V a=c+X*(.086*radius);
 V colour=C(0x462f40,0x935859,swing);
 for(int i=1;i<=16;i++){
  F angle=i*pi/8;
  V b=c+X*(.086*radius*cosf(angle))+Z*(.047*radius*sinf(angle));
  tri(project(c),project(a),project(b),colour);
  a=b;
 }
}
#include "carry.h"
void dog(V root,F yaw,F gait,F phase,F sit,F look,F pitch,F lean,bool carry,F size){
 Basis m=turn(yaw,0);F s=size;
 auto D=[&](F a,F b,F c){return root+m(a,b,c)*s;};
 auto E=[&](V p,F a,F b,F c,int col){egg(p,V{a,b,c}*s,col,m);};
 // A foot stays in world space during stance. Swing returns it along a lifted arc.
 int seq=int(t/10);
 auto track=walk::shot(seq);
 const double seconds=t-seq*10.;
 if(gait>0)phase=2*pi*track.frequency()*seconds;
 F breath=.005*sinf(t*2.73)+.002*sinf(t*5.38),b=.445+breath+.018*gait*cosf(2*phase-.42);
 look+=.046*sinf(t*1.68)+.022*sinf(t*3.57);
 pitch+=.035*sinf(t*1.9)+.033*gait*cosf(phase*2-.9);
 
 V hip=D(-.22,b-.265*sit,.019*gait*sinf(phase)),chest=D(.20,b+.03*sit-.09*lean-.01*gait*cosf(2*phase),-.014*gait*sinf(phase));
 egg(mix(hip,chest,.49),V{.395,.185,.165}*s,white,turn(yaw,atan2f((chest-hip).y,.42*s)),16);
 E(hip,.192,.192,.163,white);E(chest,.19,.219,.177,white);
 V tail=hip+m(-.13,.065,0)*s;
 for(int i=0;i<11;i++){
 F u=i*.1,w=sinf(t*(gait>0?7:3.7)-u*1.2)*(.27+.29*gait+.21*sinf(t*1.3));
 V a=tail+m(-.044,.048*sinf(u*4.6-.76-sit*1.8),.052*w)*s;
 F r=.025+.044*sinf(pi*u);rod(tail,a,r*s,fur);E(a,r,r,r,white);
 for(int j=-2;j<=2;j++)rod(a+m(0,.012,j*.013)*s,a+m(-.069,-.035-.048*sinf(pi*u),j*.02)*s,.016*s,white,.001*s);
 tail=a;
 }
 for(int side:{-1,1})for(int j:{0,1}){
 V a=(j?chest:hip)+m(0,-.054,.094*side)*s;
 if(gait>0){
  auto pad=track.sample(seconds,side,j);
  F swing=pad.swing;
  V foot{F(pad.x),F(-.002+.038*s+pad.rise),side*.114f*s};
  footShade(foot,s,swing);
  // The wrist folds under the chest, the hock trails the rear paw.
  V wrist=foot+m(j?-.024-.046*swing:-.061-.016*swing,
                 j?.074+.015*swing:.105+.017*swing,0)*s;
  V joint=mix(a,wrist,j?.48:.50)+m(j?-.046-.014*swing:.092+.039*swing,
                                    .008+.018*swing,0)*s;
  E(a,.088,.115,.074,white);
  rod(a,joint,.081*s,white,.049*s);
  E(joint,.051,.056,.049,white);
  rod(joint,wrist,.049*s,white,.033*s);
  E(wrist,.036,.041,.035,white);
  rod(wrist,foot,.033*s,white,.035*s);
  Basis toes=turn(yaw,pad.toeAngle);
  egg(foot,V{.055,.038,.046}*s,white,toes);
  for(int k=-1;k<=1;k++){
   V toe=foot+toes(.041-.006*abs(k),-.009,k*.025)*s;
   egg(toe,V{.032,.029,.019}*s,white,toes);
  }
 }else{
  V foot=D((j?.23:-.205)+(j?.12:.2)*sit,.041,side*.114);
  V knee=mix(a,foot,.48)+m(j?-.056:.091,.04,0)*s;
  E(a,.091,.123,.076,white);
  rod(a,knee,.08*s,white,.052*s);E(knee,.056,.065,.052,white);
  rod(knee,foot,.049*s,white,.036*s);E(foot,.071,.042,.049,white);
  for(int k=-1;k<=1;k++)E(foot+m(.043,-.008,k*.026)*s,.033,.029,.018,white);
 }
 }
 // Layered guard hairs on the ruff
 for(int h:{-1,1})for(int i=0;i<34;i++){
 F f=i/34.f,a=.115*sinf(i*4.17),z=h*(.132+.016*cosf(i*.94));
 V p=chest+m(a,.13-f*.192,z)*s;
 rod(p,p+m(-.046,-.066-.023*cosf(7*i),h*.018)*s,.013*s,white,.0006);}
 V neck=chest+m(.09+.126*lean,.205+.035*sit-.363*lean+.015*cosf(phase)*gait,0)*s;
 bool portrait=acting::portrait(seq);
 bool holding=carry&&!portrait&&seq!=4&&seq!=19;
 auto beat=acting::cue(seq,seconds);
 if(holding){
  beat=acting::cue(seq==5?6:seq==20||seq==22?21:11,seconds);
  if(gait){beat.glance*=.35f;beat.turn*=.35f;}
 }
 F roll=.043*sinf(t*2.9)+.12*sinf(t*1.4)*(!gait);
 if(portrait){
  look+=-.076*beat.turn;
  pitch+=(seq==14?.205:.105)*beat.nod-.035;
  roll=.017*sinf(t*2)+(seq==6?.169:-.083)*beat.tilt;
 }
 F headPitch=pitch+.026*sinf(t*2);
 Basis l=turn(yaw+look,headPitch,roll);
 bool picking=seq==3||seq==4||seq==18||seq==19;
 if(picking){
  auto pose=pickupPose(root,s,neck,yaw+look,headPitch,roll,lean,carry);
  neck=pose.neck;
  l=pose.head;
  packet(pose.centre,pose.card);
 }
 rod(chest,neck,.159*s,white,.126*s);
 E(mix(chest,neck,.47),.172,.174,.16,white);
 rod(mix(chest,neck,.52),mix(chest,neck,.66),.163*s,0x96332a);
 E(mix(chest,neck,.55)+m(.14,-.057,.04)*s,.018,.037,.027,gold);
 auto A=[&](F a,F b,F c){return neck+l(a,b,c)*s;};
 auto B=[&](F x,F y,F z,F i,F j,F k,int c){egg(A(x,y,z),V{i,j,k}*s,c,l,14);};
 if(portrait||holding)egg(neck,V{.179,.184,.179}*s,white,l,23);
 else B(0,0,0,.179,.184,.179,white);
 B(.105,-.032,0,.117,.122,.142,white);
 for(int h:{-1,1}){
 if(portrait||holding){
  // Lock the roots to the skull. Sweep the fringe around the ear and
  // taper every lock along a quadratic guide. No random sampling per frame.
  F flick=.017*beat.ears*(h==1?1:.55)+.003*sinf(t*2.6+h);
  if(holding)flick+=.012f*gait*cosf(2*phase-1.35f);
  F trail=holding?.017f*gait*cosf(2*phase-2.15f):0;
  egg(A(-.034,-.038+flick,.159*h),V{.104,.157,.061}*s,fur,l,18);
  auto lock=[&](V p,V q,V r,V width,int colour){
   V prev=p,side=width;
   for(int seg=1;seg<=4;seg++){
    F f=.25*seg;
    V tip=mix(mix(p,q,f),mix(q,r,f),f);
    V next=width*(1-f*f);
    quad(prev-side,prev+side,tip+next,tip-next,colour);
    prev=tip;side=next;
   }
  };
  for(int k=0;k<44;k++){
   F f=k/43.f, curl=.009*sinf(3.7*k),w=.5+.5*sinf(k*2.41+h);
   F x=-.116+.186*f, z=.164+.036*sinf(pi*f);
   lock(A(x,.044+flick,h*z),A(x+.014,-.066+flick,h*(z+.044)),
        A(x-.032+curl+trail,-.146-.05*sinf(pi*f)-.024*w+flick,h*(z+.015+curl)),
        l(.0055,0,h*.001)*s,k%3==0?0xffe7c2:0xeed1a7);
  }
  for(int k=0;k<36;k++){
   F a=.24+1.18*k/35, z=.164*sinf(a),x=.166*cosf(a);
   F taper=.012*sinf(7.9*k+h);
   lock(A(x,-.026,h*z),A(x,-.105,h*(z+.014)),
        A(x-.048,-.16-.031*cosf(a)+taper,h*(z+.024+taper)),
        l(-.008*sinf(a),0,h*.008*cosf(a))*s,k%4?white:0xf6dfbd);
  }
  for(int k=0;k<50;k++){
   F a=1.31*k/49, y=.178*cosf(a),z=.175*sinf(a);
   F tip=.011+.006*sinf(13.1*k+h);
   lock(A(.016,y,h*z),A(.014,y+.015,h*(z+.008)),
        A(-.021,y+tip-.014*a,h*(z+tip+.014*a)),
        l(0,-.005*sinf(a),h*.005*cosf(a))*s,k%3?white:0xffe2ae);
  }
  // Let eye motion precede the head. The inner brow follows the gaze.
  F openness=.052+.948*beat.open;
  F eyeY=.025+(.009*beat.glance-.004*beat.turn-.003)*openness;
  F eyeZ=.089*h-.006*(beat.glance-beat.turn);
  B(.143,.029,.089*h,.040,.034,.038,0xe2bea0);
  B(.164,.024,.089*h,.027,.024*openness,.031,0x2a1920);
  B(.179,eyeY,eyeZ,.016,.020*openness,.020,0x774128);
  B(.188,eyeY+.002*openness,eyeZ,.011,.016*openness,.015,0x191422);
  if(openness>.15){
   B(.198,eyeY+.01*openness,eyeZ-.005,.0048*openness,.0048*openness,.0048*openness,0x1fff9e1);
   B(.199,eyeY-.004*openness,eyeZ+.007,.0018,.0018,.0018,0x1fff6d2);
  }
  V arch=l(-.46*h,-h*(.13+.21*beat.glance),1).unit();
  V normal=l.j.cross(arch).unit();
  egg(A(.143,.05+.005*beat.glance,.09*h),V{.019,.011,.048}*s,
      white,{normal,arch.cross(normal),arch},16);
  continue;
 }
 F flap=.021*sinf(phase*2-1.31)*gait+.005*sinf(t*3)+.009*powf(max(0.f,sinf(t*2.6+h)),18);
 egg(A(-.055,-.035+flap,.157*h),V{.097,.164,.054}*s,fur,turn(yaw+look,pitch-.3-gait*.24,.19*h),15);
 for(int k=0;k<6;k++)B(-.125+.026*k,-.12+flap,.18*h,.023,.071-.004*k,.024,fur);
 F blink=1-.94*powf(max(0.f,cosf(t*1.43+.52*sinf(.74*t))),150);
 B(.144,.028,.088*h,.039,.033,.037,0xe4c6ab);
 B(.167,.022,.089*h,.024,.024*blink,.027,0x301c23);
 B(.182,.024,.09*h,.013,.019*blink,.018,0x161320);
 if(blink>.6)B(.193,.033,.089*h,.006,.006,.006,0x1fffbe6);
 B(.147,.066,.086*h,.029,.009,.038,white);
 for(int j=0;j<14;j++){F a=j*.011;rod(A(-.128+a,-.056,.197*h),A(-.16+a,-.201+.023*sinf(32*a),.206*h),.009,fur,.0008);}
 for(int j=0;j<13;j++){F a=j*.013;rod(A(-.08+a,-.086,.131*h),A(-.115+a,-.20+.025*sinf(a*19),.149*h),.012,white,.001);}
 }
 B(.189,-.093,0,.094,.047,.075,white);
 B(.213,-.074,0,.09,.02,.081,dark);
 B(.203,-.031,0,.106,.069,.089,white);
 for(int h:{-1,1}){
 B(.245,-.046,.037*h,.065,.04,.052,white);
 for(int j=0;j<3;j++)B(.245+.016*j,-.046+j*.006,.087*h,.002,.002,.002,0x896c64);
 }
 B(.297,-.01,0,.037,.035,.052,0x39232b);
 B(.317,.003,0,.019,.022,.038,0xbe716c);
 for(int h:{-1,1})B(.326,-.01,.025*h,.009,.012,.015,0x20141b);
 if(portrait&&carry){
  // Parent the top centre of the packet to the bite, including head roll.
  Basis card{l.i*cosf(.37)+l.j*sinf(.37),l.j*cosf(.37)-l.i*sinf(.37),l.k};
  packet(A(.275,-.073,0)-card.j*.091,card);
 }else if(holding){
  carryRig::draw(carryRig::pose(neck,l,s,phase,gait,t));
 }
}
#include "harbour.h"
void village(){
 // Headlands, palms, lantern strings and moored fishing boats
 seed=315;
 for(int n=0;n<32;n++){
 F x=n*1.82-33;if(x>1&&x<16)continue;
 V foot{x,-.74f,-17-rnd()*4},crown=foot+Y*(4.3+3.1*rnd())+X*(rnd()-.5);
 rod(foot,crown,.103,0x674640,.057);
 for(int k=0;k<10;k++){
 F a=k*2.4;V dir=X*cosf(a)+Z*sinf(a),side=Y.cross(dir);
 F length=.9+.94*rnd(),rise=.19+.45*rnd();
 for(int j=0;j<6;j++){
 F f=j/6.f,g=(j+1)/6.f;
 auto leaf=[&](F w){return crown+dir*(length*w)+Y*(rise*sinf(pi*w)-w*w*.36);};
 V p=leaf(f),q=leaf(g);F w=.15*sinf((f+.06)*pi);
 quad(p+side*w,p-side*w,q-side*w*.85,q+side*w*.85,j%2?0x396453:0x215452);
 }}}
 for(int k=0;k<5;k++){
 V a{-17.f+5*k,3.45f,-9.6f};
 if(k>3)break;
 rod(a,a-Y*4,.047,dark);
 for(int j=0;j<18;j++){
 auto cable=[&](F f){return a+X*(5*f)-Y*(.72*sinf(pi*f));};
 V p=cable(j/18.f);rod(p,cable((j+1)/18.f),.009,dark);
 if(j%2==1){rod(p,p-Y*.13,.009,dark);egg(p-Y*.16,{.056,.074,.056},0x1ffe28c,{},5);}
 }}
 if(bay::wide(int(t/10)))bay::fleet(int(t/10));
 else for(int i=0;i<7;i++){
 V a{F(i*3-9),-.46f+.035f*sinf(i+t),-6.6f+.32f*sinf(i*7)};
 box(a,{.72,.115,.23},i%2?0x265975:0x993331);
 box(a+Y*.114,{.731,.026,.24},0xffc47b);
 box(a+Y*.23-X*.18,{.21,.14,.19},0xf4c079);
 box(a+Y*.254-X*.18,{.19,.066,.194},0x204356);
 rod(a,a+Y*.91,.014,dark);rod(a+Y*.86,a+X*.6,.007,dark);
 }
 seed=11;
 for(int j=0;j<3;j++)for(int i=0;i<48;i++){
 F a=i*pi/24,b=a+pi/24,r=61-j*9,h=3+j+4*sinf(a*3+j)+rnd()*3;
 V p{r*cosf(a),-2,r*sinf(a)},q{r*cosf(b),-2,r*sinf(b)};
 auto hill=[&](F a){return 3.1+2.7*sin(a*4+j)+1.1*cos(a*8+j)+.5*sin(17*a);};
 for(int k=0;k<8;k++){
 F l=k/8.f,g=l+.125f;V A=mix(p,q,l),B=mix(p,q,g);
 quad(A,B,B+Y*(hill(a+(b-a)*g)+.55),A+Y*(hill(a+(b-a)*l)+.55),0x436477+j*0x030600);}
 
 }
 for(int i=0;i<26;i++){
 F x=(i-14)*2.7,z=-12-rnd()*6,h=1.1+rnd()*2;
 if(x>1&&x<17)continue;
 int wall=(int[]){0xd77b4b,0x63a2a3,0xffcf78,0xd8876c}[i%4];
 box({x,h/2,z},{1.29f,h/2,1.5},wall);
 for(int j:{-1,1}){
 V p{x,h+.86f,z},q{x+1.53f*j,h,z};
 quad(p-Z*1.75,q-Z*1.75,q+Z*1.75,p+Z*1.75,0x8d4140);
 quad({x,h,z+1.5f},p+Z*1.5,q+Z*1.5,q+Z*1.5,wall);
 for(int k=0;k<3;k++)box({x+j*.95f,-.47f,z+k-1},{.07,.55,.07},dark);
 }
 for(int j=-2;j<3;j++){
 box({x+j*.47f,h-.58f,z+1.51f},{.163,.324,.03},dark);
 box({x+j*.47f,h-.58f,z+1.55f},{.128,.28,.02},rnd()>.45?0x1ffd184:0x465978);
 box({x+j*.47f,h-.58f,z+1.58f},{.015,.286,.02},dark);}
 for(int k=0;k<8;k++)box({x, .065f+k*.121f,z+1.509f},{1.28,.007,.01},0x915749);
 for(int j:{-1,1})box({x+j*1.245f,h*.5f,z+1.55f},{.034,h*.5f,.06},0x693a39);
 if(i%3==1){
 for(int k=-3;k<=3;k++){
 V start{x+k*.31f,h-.13f,z+1.6f};
 quad(start,start+X*.31,start+X*.31+Z*.58-Y*.22,start+Z*.58-Y*.22,k%2?0xc54639:0xffd69a);
 }
 
 V a{x,0,z+2},p=a+Y*5;rod(a,p,.076,dark);
 for(int j=0;j<12;j++)rod(p+X*(j*.675)+Y*(-sin(j*pi/12)),p+X*((j+1)*.675)+Y*(-sin((j+1)*pi/12)),.012,dark);
 }
 }
 for(int i=-25;i<=25;i++){
 F x=i*.34;
 box({x,-.099f,0},{.168,.097,1.35},i%3?0xaa7257:0xc08561);
 for(int j=0;j<9;j++){
 F a=x+rnd()*.31-.155,b=rnd()*2.4-1.2;
 box({a,-.001f,b},{.0015,.0001,.16},0x875b4d);}
 for(int h:{-1,1})box({x,0,h*1.11f},{.016,.002,.016},0x554148);
 if(i%6==0){
 if(i<24){
 for(int j=0;j<12;j++){
 auto rope=[&](F f){return V{x+2.04f*f,.398f-.26f*sinf(pi*f),-1.24f};};
 rod(rope(j/12.f),rope((j+1)/12.f),.018,0xc39165);
 }}
 
 V p{x,0,-1.24};box(p-Y*.29,{.094,.91,.094},0x6c4242);
 for(int j=0;j<4;j++)box(p+Y*(.425+.03*j),{.104,.011,.104},0xd8ab70);
 }}
 for(int i=0;i<4;i++){
 V p{F(-10+i*6+.4*t)-floorf((i*6+.4*t)/33)*33,-.63f+.052f*sinf(t+i),-8.f-i};
 box(p,{1.14,.155,.36},i%2?0x426788:0xab4636);rod(p,p+Y*2.7,.022,dark);
 quad(p+Y*.28,p+Y*2.6,p+Y*.28-X,p+Y*.28-X,white);
 }
 for(int i=0;i<16;i++){
 V p{fmodf(i*7+t*1.5f,38.f)-19,3.3f+.9f*sinf(i*31)+.42f*cosf(i+t),-11.f-i*.3f};
 for(int j:{-1,1}){
 V a=p+X*(.18*j)+Y*(.13*sinf(t*5+i));quad(p,a,a+X*(.18*j)-Y*.055,p+Z*.12,0x332940);}
 }
}
#include "offer.h"
void frame(int no){
 t=no/24.f;int scene=int(t/10);u=t/10-scene;
 F v=S(u),x=0,yaw=0,pace=0,phase=t*7,sit=0,look=.15,pitch=.02,lean=0,sz=scene<8?.81:1;
 auto path=walk::shot(scene);
 if(path.speed){x=path.body(t-scene*10.);pace=path.intensity;sz=path.scale;}
 F distance=2.8,az=.72,el=.08;V aim{.18,.45,0};
 bool carry=false,legs=false,hand=false;F owner=1.22;
 night=scene<8?.16+scene*.045:scene<12?.11:.6;
 F solar=.166-.012*(scene%8);
 switch(scene){
 case 0:distance=10-v*4;az=.14;el=.16-.09*v;aim={0,.78,0};sit=1;look=.55*v;break;
 case 1:distance=2.4;az=.1+.45*v;el=-.05;aim={x+.26f,.38,0};break;
 case 2:legs=true;sit=ramp(21,23);look=.5;pitch=.51*ramp(22,24);distance=3-v*.7;az=-.21;el=.05;break;
 case 3:legs=true;distance=1.6;el=.77;aim={.73,.21,0};az=.36;lean=ramp(36,40);pitch=-.21*lean;break;
 case 4:carry=true;lean=1-ramp(40,43);look=1.23*ramp(42,46);pitch=.15-.36*lean;distance=1.8-.6*v;az=.49-.29*v;aim={.36f,.43f-.19f*lean,0};el=.105;break;
 case 5:carry=true;legs=true;pitch=.36;look=.1;distance=2.3;az=.63;el=.29;aim={.55,.53,0};sit=ramp(54,56);break;
 case 6:carry=true;sit=1;look=.32;az=1.22+.45*v;distance=1.14-.12*v;aim={.31,.57,.025};el=.13;pitch=.14;break;
 case 7:distance=5+2*v;az=.28;aim={x,.54,0};el=.19;night=.26+.54*v;break;
 case 8:case 9:case 10:aim={x+.24f,.49,0};az=scene==8?.12:(scene-8)*.54;el=.08;distance=scene==8?3.7:scene==9?2.08-.37*v:4;carry=true;night=(scene-8)*.35;break;
 case 11:sit=1;carry=true;pitch=.12;distance=1.4+.8*v;az=1.64-.42*v;aim={.38,.68,0};el=.1;break;
 case 12:distance=1.55;el=.04;az=.08;aim={x,.25,0};night=.33;break;
 case 13:sit=ramp(130,134);legs=true;look=.26;pitch=.5-.77*ramp(135,139);distance=3.3;az=-.42;el=.08;break;
 case 14:sit=1;pitch=-.36+.25*v;distance=1.25;az=.65+.5*v;aim={.36,.659,0};el=.05;night=.72;break;
 case 15:sit=1;legs=true;az=.15;el=.18;distance=6+3*v;aim={.7,.7,0};solar=.09-.08*v;night=.71+.2*v;break;
 case 16:sit=1;legs=true;hand=true;aim={.74f,.74f-.16f*v,0};distance=2.1;az=.22;el=.19;pitch=.15*ramp(160,162)-.34*ramp(163,170);look=.15+.36*sinf(pi*u);break;
 case 17:sit=1;legs=true;hand=true;aim={.685f,.49f-.14f*ramp(172,177),0};distance=1.89-.21*v;az=-.18;el=.41;pitch=-.19-.34*ramp(170,174.5);look=.15-.12*ramp(170,173);break;
 case 18:legs=true;sit=1-ramp(182,185);lean=ramp(185,190);pitch=-.2*lean;distance=2.34;az=.24;aim={.51,.41,0};el=.01;break;
 case 19:carry=true;lean=1-ramp(190,195);pitch=.27*v-.2*lean;look=.6*v;distance=1.88-.48*v;az=.94;el=.14;aim={.46f,.7f-.44f*lean,0};break;
 case 20:carry=true;legs=true;pitch=.35;distance=3.2;az=.64;el=.22;aim={.53,.52,0};sit=ramp(203,207);break;
 case 21:carry=true;sit=1;look=.45;pitch=.1;distance=1.21-.15*S((u-.33)/.46);az=1.42+.23*v;el=.03;aim={.4,.69,.066};night=.48;break;
 case 22:carry=true;distance=2.3+v*2;az=.17;el=.04;aim={x+.18f,.53,0};night=.43+.3*v;break;
 case 23:legs=true;sit=1;distance=4+6*v;az=.25-.23*v;el=.12+.135*S(u/.77);aim={.57f+.36f*v,.76f,0};pitch=.32-.35*ramp(232,235);look=.15-.92*ramp(232,235);night=.65+.32*v;solar=.08-.07*v;break;
 }
 zoom=1545;eye=aim+V{sinf(az)*cosf(el),sinf(el),cosf(az)*cosf(el)}*distance;
 fw=(aim-eye).unit();rt=fw.cross(Y).unit();up=rt.cross(fw);
 sun=V{.39f,solar,-1}.unit();
 if(bay::wide(scene)){
  V camera=eye;
  buf=bay::reflection;
  for(int i=0;i<N;i++)buf[i].z=500;
  bay::reflectCamera();
  village();
  bay::reflectCamera();
  eye=camera;
  buf=mainView;
 }
 backdrop();village();
 if(bay::wide(scene))bay::resolve(scene);
 V root{x,.005,0};
 fill(shadow,shadow+N,0);casting=true;
 dog(root,yaw,pace,phase,sit,look,pitch,lean,carry,sz);
 if(hand)offer::draw(t);
 else if(legs&&bay::wide(scene)){
  for(int h:{-1,1}){
   V a{owner+.055f*h,.106f,.154f*h};
   rod(a,a+Y*.96,.076,0x294156,.117);
  }
  egg({owner,1.25,0},{.166,.32,.24},dark);
 }
 else if(legs)box({owner,.7,0},{.13,.7,.19},dark);
 casting=false;
 for(int i=0;i<N;i++)if(shadow[i]&&buf[i].z<15){
 V ray=fw+rt*((i%W-W/2)/zoom)+up*((H/2-i/W)/zoom);
 V q=eye+ray*buf[i].z;
 // A long plank interpolates camera depth imperfectly. For wide shots
 // test the ray against the top plane before clipping at the deck edge.
 bool deck=abs(q.y)<.06&&abs(q.z)<1.35;
 if(bay::wide(scene)&&ray.y<0){
  F hit=(-.002f-eye.y)/ray.y;
  deck=abs(eye.z+ray.z*hit)<1.35&&buf[i].z>hit-.08&&buf[i].z<hit+.95;
 }
 if(deck)buf[i].c=buf[i].c*.6+V{5,9,24};
 }
 if(hand)offer::draw(t);
 else if(legs){
 egg({owner,.014,0},{.38,.012,.34},0x563341);
 egg({owner,1.51,0},{.166,.17,.258},0xe6d8bd);
 rod({owner,1.5,0},{owner,1.76,0},.094,0xce805e);
 V head{owner-.045f,1.785f+.009f*sinf(t*2),0};
 Basis face=turn(scene==23?1.23f*ramp(232.6,235.8):0,scene==23?.245f*(1-ramp(232.6,235.8)):0);
 egg(head,{.14,.183,.137},0xe6a172,face);
 egg(head+face(.031,.067,0),{.151,.149,.153},0x231c29);
 for(int j:{-1,1}){
 egg(head+face(0,0,.13f*j),{.033,.05,.023},0xde906b);
 egg(head+face(-.129f,.002f,.051f*j),{.013,.009,.01},dark);
 V shoulder{owner,1.5f,j*.225f},elbow{owner-.034f,1.19f,j*.266f};
 rod(shoulder,elbow,.093,0xe6d8bd,.074);egg(shoulder,{.095,.1,.093},0xe6d8bd);
 {
 V wrist{owner-.12f+.025f*sinf(t*2),.883f,j*.254f};
 rod(elbow,wrist,.072,0xdc956f,.045);egg(wrist,{.052,.096,.042},0xd38c65);}
 }
 egg(head+face(-.14,-.031,0),{.035,.029,.025},0xe29b72);
 }
 
 if(!pace)egg(root+X*.115,{.414,.006,.151},0x513746,{},10);
 if(!pace)for(int j:{-1,1})for(int h:{-1,1})egg(root+V{j*.2f,.005,h*.1f},{.112,.006,.066},0x533646,{},7);
 if(legs&&!hand){
 for(int h:{-1,1}){
 V a{owner+.055f*h,.106f,.154f*h};
 egg(a-X*.064,{.176,.083,.074},0x283243);
 egg(a-X*.065-Y*.041,{.18,.046,.078},0xded0bd);
 rod(a,a+Y*.96,.076,0x294156,.117);rod(a+Y*.11,a+Y*.16,.086,0x4a6070);
 }
 box({owner,1.25,0},{.146,.29,.226},0xe6d8bd);
 }
 dog(root,yaw,pace,phase,sit,look,pitch,lean,carry,sz);finish();
}
#ifndef PICKUP_TEST
int main(int argc,char**argv){
 atmosphere();int first=atoi(argv[1]),end=atoi(argv[2]),step=argc>3?atoi(argv[3]):1;
 for(int i=first;i<end;i+=step){frame(i);fwrite(out,1,sizeof(out),stdout);}
}
#endif
