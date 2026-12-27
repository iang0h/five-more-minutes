// Shots 16 and 17 share one clock, so a cut never resets the reach.
namespace offer {
V joint(V a,V b,V hint,F upper,F lower){
 V delta=b-a,axis=delta.unit();
 F d=sqrtf(delta.dot(delta));
 F along=(d*d+upper*upper-lower*lower)/(2*d);
 V bend=(hint-axis*hint.dot(axis)).unit();
 return a+axis*along+bend*sqrtf(max(0.f,upper*upper-along*along));
}
struct Pose {
 V hip, shoulder, elbow, wrist, paper, grip;
 Basis card, body, fingers;
 F open, bend;
 V ankle(int side)const{return{1.22f+.055f*side,.106f,.154f*side};}
 V socket(int side)const{return hip+Z*(.154f*side);}
 V knee(int side)const{return joint(socket(side),ankle(side),V{-1,0,.11f*side},.458,.45);}
};
Pose at(F time){
 auto ease=[&](F a,F b){return S((time-a)/(b-a));};
 F low=ease(161.5,173.4);
 F lift=ease(174.3,179.85);
 F bend=ease(161,173)*(1-lift);
 V hip{1.22f+.29f*bend,.994f-.51f*bend,0};
 Basis body=turn(0,1.18f*bend);
 V shoulder=hip+body(0,.507,.225);
 F flat=ease(168,173.3);
 Basis card=turn(2.28f+(pi-2.28f)*flat,.24f+(pi*.5f-.24f)*flat);
 // The far edge stays between the fingers until the last few centimetres.
 F release=ease(173.64,173.91);
 V paper=mix({.966,.828,.161},{.731,.071,0},low)-Y*(.064f*release);
 paper=paper+V{-.144,0,.199}*sinf(pi*low);
 F open=ease(173.22,173.65);
 V grip=paper+card(0,.091,-.144)+Y*(.064f*release)+X*(.073f*open);
 grip=mix(grip,{1.087,.766,.296},lift)+V{-.077,.105,.286}*sinf(pi*lift);
 Basis palm=lift>0 ? turn(pi,pi*.5f-1.38f*lift) : card;
 V wrist=grip+mix(card(.05,.111,-.054),palm(.018,.117,0),lift);
 V elbow=joint(shoulder,wrist,{.42,-.1,1},.352,.333);
 return{hip,shoulder,elbow,wrist,paper,grip,card,body,palm,open,bend};
}
void draw(F time){
 auto p=at(time);
 int denim=0x294156,linen=0xe6d8bd,skin=0xe9a071;
 for(int h:{-1,1}){
  V ankle=p.ankle(h),knee=p.knee(h),hip=p.socket(h);
  egg(ankle-X*.064,{.176,.083,.074},0x283243);
  egg(ankle-X*.065-Y*.041,{.18,.046,.078},0xded0bd);
  rod(ankle,knee,.073,denim,.094);
  rod(mix(ankle,knee,.16),mix(ankle,knee,.26),.086,0x4a6070);
  egg(knee,{.095,.093,.093},denim);
  rod(knee,hip,.093,denim,.119);
  egg(hip,{.119,.122,.118},denim);
 }
 V top=p.hip+p.body.j*.507;
 egg(p.hip,{.157,.149,.245},denim,p.body);
 egg(mix(p.hip,top,.48),{.175,.36,.246},linen,p.body,18);
 egg(top,{.16,.14,.254},linen,p.body);
 V head=top+p.body(-.04,.285,0);
 rod(top,head,.089,skin);
 egg(head,{.14,.183,.137},skin,p.body);
 egg(head+p.body(.031,.067,0),{.151,.149,.153},0x231c29,p.body);
 egg(head+p.body(-.14,-.031,0),{.035,.029,.025},skin,p.body);
 for(int h:{-1,1}){
  egg(head+p.body(0,0,.13*h),{.033,.05,.023},skin,p.body);
  egg(head+p.body(-.129,.002,.051*h),{.013,.009,.01},dark,p.body);
  V brow=head+p.body(-.132,.037,.052*h);
  rod(brow-p.body.k*(.018*h),brow+p.body.k*(.023*h),.008,0x452838,.005);
  V a=top+Z*(h*.225);
  V w=h==1?p.wrist:mix({1.1,.883,-.254},{.87,.373,-.295},p.bend);
  V b=h==1?p.elbow:joint(a,w,{1,0,-1},.352,.333);
  egg(a,{.098,.102,.099},linen);
  rod(a,b,.095,linen,.074);
  rod(mix(a,b,.83),b,.083,0xe2c69e,.079);
  egg(b,{.071,.071,.071},skin);
  rod(b,w,.071,skin,.041);
  if(h<0){
   egg(w-Y*.033,{.044,.065,.036},skin);
   for(int j=0;j<4;j++){
    V knuckle=w+V{(j-1.5f)*.021f,-.067,0};
    V tip=knuckle+V{.012f,-.064f+.007f*abs(j-1),.018};
    rod(knuckle,tip,.013,skin,.009);
    egg(tip,{.01,.014,.01},skin);
   }
   rod(w-Y*.02,w+V{-.055,-.085,.024},.023,skin,.014);
  }
 }
 packet(p.paper,p.card);
 // Shape the hand around the edge. Four fingers underneath, thumb above.
 V dir=(p.wrist-p.grip).unit();
 V side=p.fingers.i.cross(dir).unit();
 V normal=dir.cross(side);
 Basis m{normal,dir,side};
 V palm=mix(p.wrist,p.grip,.63);
 V band=mix(p.wrist,p.elbow,.25);
 rod(mix(p.wrist,p.elbow,.19),mix(p.wrist,p.elbow,.30),.053,0x382e32);
 egg(band+Z*.045,{.029,.029,.013},0xcf9855);
 egg(band+Z*.054,{.024,.024,.011},0x1a2536);
 rod(band+Z*.066,band+V{.012,.008,.066},.002,0xffdea1);
 rod(band+Z*.066,band+V{-.002,.018,.066},.002,0xffdea1);
 egg(p.wrist,{.043,.049,.047},skin,m);
 egg(palm,{.032,.067,.06},skin,m,16);
 auto digit=[&](V a,V b,V c,F r){
  rod(a,b,r,skin,r*.93);egg(b,{r,r,r},skin);
  rod(b,c,r*.93,skin,r*.79);egg(c,V{r,r,r}*.8,skin);
 };
 for(int n=0;n<4;n++){
  F z=(n-1.5f)*.027f;
  V tip=p.grip+p.fingers(-.016-.019*p.open,-.045+.006*abs(n-1),z);
  digit(palm+m(-.012,-.01,z),p.grip+p.fingers(-.022,.005,z),tip,.014);
 }
 digit(palm+m(.012,0,-.037),p.grip+p.fingers(.037,.006,-.042),
       p.grip+p.fingers(.021+.042*p.open,-.05,-.015),.021);
}
}
