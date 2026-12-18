void flame(float y,float h,float speed,float power=1,float cold=0){
 if(h<=3||power<.004)return;
 C deep=mix(C{167,7,5},C{6,66,112},cold);
 C hot=mix(C{246,59,6},C{10,177,225},cold);
 C blaze=mix(C{255,215,84},C{91,204,247},cold);
 for(int j=max(0,int((y-h)*S));j<min(H,int(y*S));j++){
 float v=(y-j/S)/h,z=j/S;float b=t*speed;
 for(int i=0;i<W;i++){
 float u=i/S;
 Tex q=T(u*1.57f+t*44,z*.92f+b*1.8f);Tex n=T(u*2.02f+q.b*43+t*31,z*.72f+b);
 float a=(.55f-v)*1.68f+q.a*.116f+n.a*.16f+n.b*.13f+.05f*q.b;
 a=max(0.f,a);
 C c=deep*s(0,.44,a)+hot*sq(a)+blaze*sq(a*a);
 pic[j][i]+=c*(power*s(1,.76f,v)*s(0,.21f,v));
 }}
}
void meadow(float horizon,float travel,float bright,float height,float wind){
 for(int layer=0;layer<5;layer++){
 float f=layer*.25f,base=horizon+f*(957-horizon);
 C shade=mix(C{35,10,17},ink,f);
 vector<P> v;
 auto land=[&](float x){return base+(24+29*f)*sinf((x+travel*(.35f+1.7f*f))*.0059f+layer*1.54f)+6*sinf(.024f*(x+travel)+layer);};
 for(int i=-1;i<=161;i++)v.push_back({i*10.f,land(i*10)});
 v.push_back({1610,1400});v.push_back({-10,1400});poly(v,shade);
 float offset=travel*(.35f+1.7f*f);
 for(int i=int(offset/3)-80;i<int(offset/3)+645;i++){
 int n=i+layer*7391;
 P u={i*3-offset,land(i*3-offset)+3};
 float h=(.29f+.81f*R(n+331))*(27+142*f*f)*height;
 float q=wind+sin(.016f*u.x+t*3+layer*.6)*.21f+.21*r(n+672);
 P dir={-sinf(q),-cosf(q)};
 P top=u+dir*h;
 P joint=u+P{-sinf(q*.55f),-cosf(q*.55f)}*(.6f*h);
 C c=mix(red,lite,R(n+291))*(.28f+.82f*sq(R(n+62)))*bright;
 line(u,joint,mix(shade,c,.27f),.68f+1.46f*f);
 line(joint,top,c*.69f,.64f+f);
 P k=top+dir*(h*.19f);
 if(R(n)<.31){
 line(top,k,c,1+2.4*f);
 if(layer>=2)for(int j=1;j<6;j++){
 P p=mix(top,k,j/6.f);line(p,p+dir.rot((j%2?1:-1)*.61f)*(.093f*h),c,.58+f*.63);}
 if(R(n+51)<.2)glow(k,6+6*f,c*.52);}
 }}
}
void glory(P p,float rad,float ang,float a,int levels=3,float aspect=1,float blaze=0){
 if(a<.002||rad<1)return;
 auto q=[&](float an,float l){P r=polar(an,l*rad);r.y*=aspect;return p+r;};
 C col=mix(gold,lite,blaze);
 for(int l=0;l<levels;l++){
 float f=1+l*.285f;
 int n=16+l*8;
 float theta=(l%2?-1:1)*ang*(1-.21f*l);
 ring(p,f*rad,col,1.48,a*.94,0,tau,aspect);
 ring(p,(f+.018f)*rad,col,.75,a*.74,0,tau,aspect);
 for(int i=0;i<n;i++){
 float an=theta+i*tau/n;
 float glint=.48f+.42f*sinf(an*3-t*2+l);
 for(int j:{-1,1}){
 P before=q(an,f),k;
 for(int m=1;m<=30;m++){
 float u=m/30.f;
 float adv=u*3.14f/n;
 float v=f+(.19f+.08f*glint)*sq(sinf(u*pi*.5f))+.034f*sin(u*4*pi);
 k=q(an+j*adv,v);
 line(before,k,col,.77f+.59f*glint,a*.92f,true);
 before=k;}
 for(int m=1;m<=14;m++){
 float u=m/14.f;
 float adv=(.62f*sinf(u*pi)+.17f*sinf(u*2*pi))*pi/n;
 P d=q(an+j*adv,f+.23f*u);
 P e=q(an+j*(adv*.79f),f+.25f*u+.03f);
 line(d,e,col,.71,a*.62,true);
 }
 }
 P head=q(an,f+.22f);
 line(q(an,f-.07f),head,lite,1.13,a*.87,true);
 dot(q(an,f-.02f),2.3f,lite,a);
 gem(head,2.2f+min(4.f,rad*.008f),i%2?red:ice,a);
 if(i%3==0)star(head,5+7*glint,lite,a*.57);
 for(int k=0;k<8;k++){
 float alpha=an+k*tau/(n*8);
 line(q(alpha,f+.026f),q(alpha,f+.043f+.04f*(k%4==0)),gold,.9,a*.84,true);
 }}
 }
}
void embers(int n,float v,float a,float swirl,C c=gold){
 for(int i=0;i<n;i++){
 float f=fract(R(794+i)+v*(.52f+R(i+2727))*.001f),z=R(i+248);
 float x=800+r(i+811)*980+200*sinf(t*.84f+3*f+i)*f+f*swirl;
 float y=1030-f*1215;
 float u=a*(.50f+.48f*cosf(i+t*(1+3*z)))*s(1,.7,f);
 P p={x,y},d={swirl*.001f+cosf(t*.84f+3*f+i)*.37f,-1};
 C b=mix(red,c,z);float h=2+23*sq(z);
 line(p,p+d*h,b,.51f+1.35f*z,u,true);glow(p+d*h,1.5+4*z,b*u*1.84);
 if(i%4==0)glow(p+d*h,4+14*z,b*u*.37);
 }}
void blossom(bool late){
 float start=late?at(424):at(192),rel=t-start;
 float u=st(start,start+10),bud=st(start+8,start+17.8),reach=st(start+14,start+19.38);
 float big=st(start+17.6,start+20.1),close=st(start+19.37,start+28.1);
 float peak=st(start+25.8,start+33.4);
 float detach=st(start+32.6,start+40.6),away=st(start+38,start+50.3);
 float boil=st(start+3,start+12)*st(start+34,start+26);
 float expansion=1+.019f*kick+.008f*lo;
 float w=late?-1:1;
 float tx=800+175*w*(1-big)*cosf(rel*.236f)+248*peak*sinf(rel*.419f)*(.97f-away);
 float ty=420-102*u+122*big-60*peak+35*peak*cosf(rel*1.12f);
 P sun={tx,ty};
 C light=mix(C{166,31,9},C{255,110,18},u);
 C hor=mix(C{82,19,21},C{210,38,11},boil);
 float cooling=late?.76f*st(start,start+9)*st(start+25,start+16):st(start+32,start+43);
 sky(sun,mix(C{16,4,16},night,cooling),mix(hor,C{14,35,63},cooling),mix(light,C{46,65,109},cooling),w*rel*14,1.06f+.25f*hi,1.66);
 float rad=(187+41*u+104*big+226*close+250*peak+69*sinf(rel*.46f))*expansion;
 moon(sun,rad,mix(vermilion,gold,boil)*(.87+.28*lo),.024,.96*(1-close));
 glory(sun,rad*.97f,rel*.105f, (.42f+.43f*big+.14f*hi)*st(start+36,start+31),2+(rel>18),1,.3);
 float sink=big*364+close*468;
 for(int i=0;i<4;i++){
 float f=i/3.f;
 hills(w*rel*(21+23*f),465+98*i+sink,278-46*i,591+81*i,mix(C{84,8,15},ink,f),C{157,26,5}*(1-f*.38),262+i*847,.96);}
 flame(851,495+277*boil+55*lo,135,(.51+.39*boil-.39*big)*(1-cooling));
 if(rel<21.5){
 if(late){
 float ascent=st(start+1,start+17);
 glory(sun,rad*.73f,-rel*.22f,ascent*.92f,2,1,.9);
 lamps(660,rel*.51f,t*45,ascent*.87f,53*sinf(t),1.14);
 }
 float climb=st(start+2,start+11);
 float x=800-w*(253*(1-climb)+91*climb);if(late)x+=84-118*reach;
 float y=650-88*reach-(late?116:0);
 float sc=(1.22f+.15f*sinf(rel*.51f)+.76f*reach)*(late?1.27f:1.f);
 float feet=y+sc*(late?168:131);
 meadow(feet-15+sink,rel*w*13,1.05,1.05+.32f*reach,.51f+.24f*cosf(t*2));
 boy({{x,y+sink+3*sin(t*4)},sc},late?1:0,.53f*sinf(rel*4.6f)*(1-reach));
 if(late){
  Mat g{{x,y+sink+3*sin(t*4)},sc};
  float s=12*sinf(t*2.93f);
  auto v=g.curve({{-11,26},{-23,35},{-31,81},{-78+s,104+s},{-56+s,107},{-41,124},{-12,109},{4,105},{21,112},{37,96},{20,61},{26,28},{15,26}});
  poly(v,C{10,12,21});path(v,gold,sc*.84,.79);
  for(int i=0;i<10;i++)path(g.curve({{-11+2*i,32},{-20+3*i,49},{-30+5*i,86},{-60+8*i+s,105+s*.56f}}),i%3?C{70,67,77}:gold,.81*sc,.4);
  gem(g({1,34}),5*sc,red);glow(g({1,34}),16*sc,gold*.48);
 }

 }
 float heart=st(start+6.7,start+11.4);
 if(heart>.001){
 float angle=w*(rel*.098f+.8f*close+1.11f*detach);
 float size=heart*(27+79*bud+29*reach+214*big+226*close+172*peak-482*detach)*(1+.041f*kick+.017f*mid);
 P aim=sun+P{(1-big)*23*sinf(rel*1.32f),(1-big)*(209-116*bud)};
 if(late)aim=aim+P{(1-bud)*127,-113*(1-big)};
 if(!late){
 if(detach<.95){
 flower(aim,size,angle,.91f-.81f*big+.47f*sinf(rel*.69f)*peak,.21f+.44f*bud+.38f*big,1.63f*detach,1,.08f);
 }
 }else{
 flower(aim,size,angle,.33f+.28f*sinf(rel),.26f+.39f*bud+.31f*big,0,1,.56f);
 }
 if(rel>17){
 for(int i=0;i<9;i++){
 float m=st(start+18.6+i*.62f,start+20.9+i*.62f)*st(start+36-i*.59f,start+31-i*.59f);
 if(m<.01)continue;
 float a=i*tau/9-angle;
 P pt=aim+polar(a,size*(1.19f+.14f*sinf(t+i)));
 flower(pt,78*m*(1+.131f*lo),-angle+i,.54f*sinf(a*4+t),.82f,0,1,.43f,i*8+4);
 }}
 }
 float vel=rel*111+st(start+36,start+50)*1118;
 embers(2060,vel,.81+hi*.49,-140);
 petals(210,-72*rel,-vel,-.11f*rel,1+big*1.33f,.7f+lo*.23f,.21f);
 if(!late){
 if(big>.01)tracers(sun,1320,rel*(.41f+.004f*big),big*(.57f+.32f*lo),.78);
 if(detach>.001){
 float spin=rel*.31f;
 float m=s(0,.46f,detach);
 for(int i=0;i<580;i++){
 float z=fract(R(i+428)+away*(1.4f+R(i+971)));
 float an=i*2.4f+spin+z*1.39f;
 float d=85+z*z*976;
 float g=R(i+262);
 P center=sun+polar(an,d*(.64f+.48f*g));
 float sz=(14+48*g)*z;
 P x=polar(an+t*.88f+i,sz),y=x.perp()*(.48f*sinf(i+t*2));
 P a=center-x,b=center+y,c=center+x,e=center-y;
 float opacity=m*s(1,.86,z)*s(.03,.2,z);
 C color=mix(red,lite,R(i+528)*.43f);
 tri(a,b,c,ruby,color,color*1.4,opacity);tri(a,e,c,ruby,color*.64,color*1.4,opacity);
 P h=c*.62f+b*.38f+y*.32f;P k=c*.61f+e*.39f-y*.24f;
 tri(b,c,h,color,color*1.4,lite,opacity);tri(e,c,k,ruby,color*1.4,color,opacity);line(a,b,gold,1.24,opacity,true);line(b,h,gold,.85,opacity,true);line(h,c,lite,1,opacity,true);
 }
 float width=(216+124*sinf(away*5.2f));
 glory(sun,width,-rel*.61,m*(.78f+.21f*lo),3,1,.54);
 float bs=(1.23f+.93f*sinf(away*4.2f))*m;
 boy({sun+P{0,(-67*bs)},bs,.22f*sinf(t*.78f)},0,.71f*sinf(t*4));
 for(int i=0;i<4;i++){
 float v=fract(t*.39+i*.25f);ring(sun,v*v*983,red,2,m*(1-v));}
 }
 }
 float flash=bell((rel-19.36)/.18f)+bell(rel/.56f)*.67f;
 glow(sun,1602,lite*(flash*1.2f));blm=.84f-.27f*close+.26f*detach;
}
