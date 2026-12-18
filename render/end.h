void fireworks(P p,float life,float radius,int seed,C col,float strength=1){
 if(life<=0||life>=1.08f)return;
 float light=expf(-life*21);
 float k=1-expf(-life*3.01f);
 glow(p,radius*1.17f,col*(light*strength));star(p,radius*.22,lite,light*strength);
 for(int i=0;i<398;i++){
 float velocity=radius*sqrtf(max(.01f,1-sq(r(i+seed))))*(.65f+.45f*R(seed+323+i));
 float ang=2.39996f*i+.07f*r(seed+7619+i);
 P direction=polar(ang,velocity);float w=R(i+252+seed),delay=.4f+.69f*R(i+798+seed);
 float a=strength*s(delay,delay*.6f,life)*(.62f+.38f*cosf(i+t*9));if(a<=.01)continue;
 C c=mix(col,lite,w*.69f);
 P prev;
 for(int j=0;j<=7;j++){
 float u=max(.0f,life-.022f*j);
 P q=p+direction*(1-expf(-u*3))+P{u*u*61,u*u*(112+52*w)};
 if(j)line(q,prev,c,.79f+.78f*w,a*sq(1-j/8.f),true);
 else{
 glow(q,2+3*w,c*a*1.78);
 if(i%4==0)glow(q,9+7*w,col*a*.47);}
 prev=q;}
 }}
void skies(float base,float a,float speed=1){
 if(a<.001)return;
 float u=(t-base)/(4*dt)*speed;
 for(int i=int(floorf(u))-2;i<=int(floorf(u));i++){
 if(i<0)continue;
 int n=i*2548+113;
 P pos={800+(i%2?-1:1)*(296+316*R(n)),123+395*R(n+3)};
 C col=(i%3==1?red:i%3?ice:gold);
 fireworks(pos,(u-i)*.62f,216+153*R(n+63),n,col,a);
 }}
void constellations(float u,P focus,float a){
 for(int i=0;i<22;i++){
 float z=fract(i/22.f+u*.134f);
 float rad=35+z*z*z*1180;
 float op=a*s(0,.31,z)*s(1,.67,z);
 float an=2.4f*i+.33f*t;
 ring(focus,rad,i%2?gold:red,1.23,op*.77,an,an+4.97f);
 if(i%4==1)for(int j=0;j<33;j++){
 float k=an+tau*j/33;
 P p=focus+polar(k,rad);
 P d=focus+polar(k+.038f,rad*1.066f);
 line(p,d,gold,.98f,op,true);line(d,focus+polar(k+.084f,rad),gold,1.41f,op,true);
 gem(d,rad*.006f,red,op);
 }
 }}
void ascent(){
 float rel=t-at(464);
 float skyward=st(at(464),at(480)),launch=st(at(473),at(491)),dive=st(at(482),at(508)),light=st(at(504),at(524)),vanish=st(at(518),at(529));
 float front=st(at(490),at(497))*st(at(518),at(503));
 float d=rel*62+359*dive;
 P sun={841+216*sinf(rel*.33f)*(1-light),377+140*sinf(rel*.28f)*(1-light)};
 C haze=mix(C{186,46,12},jade,launch);
 sky(sun,mix(C{38,1,17},night,launch),haze,mix(C{177,23,6},C{52,155,178},launch)*(.84+.22*lo),d*.31,1.33,1.66);
 float scale=314+160*launch+71*sinf(rel*.45f);
 float arc=st(at(464),at(471));
 moon(sun,scale,mix(vermilion,lite,launch),.061f+.35f*front,.94*(1-dive));
 glory(sun,scale,-rel*.26,(1-dive)*(.67f+.33f*lo),3,1,.35f);
 if(dive>.01)constellations(rel,sun,dive);
 skies(at(466),(.57f+.34f*hi)*(1-.66f*dive));
 float y=671+55*sinf(rel*.47f)+skyward*144+dive*627;
 for(int i=0;i<4;i++){
 float f=i/3.f;
 hills(d*(.33f+.85f*f),y-145+77*i,331-55*i,733,mix(C{67,41,50},ink,f),haze*.64f,638+i*29,.67f,0,i>1?49:0);
 }
 if(y<883)water(y+16,sun.x,haze*.47f,d);

 if(skyward<.99)flame(976,635,173,(1-skyward)*.61);
 lamps(1220,rel*.97,t*65,.78*arc,112*sinf(rel*.61),.87);
 float spin=rel*.57f;
 for(int i=0;i<13;i++){
 float dx=(i%2?1:-1)*(.29f+.095f*i);
 float sz=(.28f-.013f*i)*launch;
 float f=rel*1.23f+i;
 P pos=sun+P{dx*513+72*sinf(.74f*f),dive*72+141*sinf(f*.83f)+181*R(765+i)};
 if(sz>.008)crane({pos,sz,.25f*sinf(f)},f*3.48f,1,.33f,false,.83);
 }
 P p={781+(1-light)*(324*sinf(rel*.57f)+95*cosf(rel*.89f)),434+91*sinf(rel*.88f)+92*front};
 float ang=.19f*sinf(rel*1.48f)+.18f*cosf(rel*.74f)-.16f*(1-arc);
 float rear=st(at(464),at(478))*st(at(508),at(499))+st(at(508),at(516));
 float size=(1.43f+.56f*cosf(rel*1.12f)+.61f*front+.51f*light)*(1-.86f*vanish);
 for(int i=0;i<22;i++){
 float f=i/21.f;vector<P>v;
 float offset=1.1f*(f-.5f);
 for(int j=0;j<=110;j++){
 float u=j/110.f;
 float x=-u*size*(457+172*f+36*cosf(i));
 float w=.5f+.5f*sinf(rel*.96f+f*3);
 float y=(.27f*u+.73f*sqrtf(u))*size*(offset*(311+134*w)+96*sinf(u*8-t*3.5f+f*4)+41*sinf(u*16-t*4+f*2));
 v.push_back(p+P{x,y}.rot(ang-pi*.5f*rear));
 }
 C c=i%4?mix(red,gold,f*.53f):ice;
 silk(v,(4+13*R(i+43))*size,.69f+.28f*hi,i*3,c);
 for(int k=4;k<109;k+=5)glow(v[k],2+5*R(k+i),gold*(.52+.36f*sinf(k*4+t*3)));
 }
 crane({p,size,ang},rel*3.42f,rear,.83f-.26f*launch,true);
 flower(p+P{0,11*size},size*19.4f,rel,.25f,1,0,1,.43f);
 tracers(sun,1360,rel*.8,(.54f+.4f*lo)*dive,1.27f);
 petals(302,-201*rel,-157*rel,.15f*rel,1.7f,.74f+.15f*lo,.28f);
 embers(1810,rel*188,.79f,-157);
 if(light>.001){
 float f=st(at(509),at(526));
 for(int i=0;i<18;i++){
 float an=i*tau/18+rel*.42f;
 float radius=(920-682*f)*(1+.085f*sinf(4*an+rel));
 P pos=sun+polar(an,radius);
 flower(pos,((i%2?51.f:82.f)+9*lo)*light,an,.67f*sinf(rel+an),.95,0,1,.36f,45*i);
 }
 }
 glow(sun,1805,lite*(1.73f*bell(rel/.24f)+1.19f*bell((t-at(528))/.27f)));blm=.81f;
}
void crest(Mat m,float amount,float sway){
 if(amount<.004)return;
 C bronze{155,57,19};
 for(int j:{-1,1}){
 Mat b=m.sub({j*62.f,-168},amount,0,j);
 for(int i=0;i<11;i++){
 float u=i/10.f;
 float angle=.18f+u*1.39f+.038f*sinf(t*1.64+i*.29f);
 float h=164+73*sinf(pi*u)+29*cosf(5*pi*u);
 Mat g=b.sub({0,0},1,angle);
 auto v=g.curve({{0,0},{-9,-51},{-19,-118},{0,-h},{32,-95},{4,-48},{0,0}});
 poly(v,C{51,17,19});path(v,gold,1.7*m.sc);
 for(int k=0;k<19;k++){
 float f=k/19.f;
 P d=g({0,-h*f}),a=g({(k%2?-1:1)*(3+12*sinf(f*pi)),-h*f-16});
 line(d,a,lite,m.sc*.88,.89);
 }
 line(g({0,0}),g({0,-h}),gold,1.2*m.sc);
 P top=g({0,-h});gem(top,6.8*b.sc,i%3?red:ice);star(top,7.8*m.sc,gold,.54f+.31f*sinf(i+t*3));
 if(i<4)continue;
 float length=77+132*R(i+124);
 Mat e{top,b.sc,.09f*sinf(t*1.67f+i*.51f)+sway};
 for(int k=1;k<17;k++){
 P pos=e({0,k*length/16});
 line(e({0,(k-1)*length/16}),pos,gold,.82*m.sc);
 dot(pos,(k%3?1.6:3.2)*b.sc,k%3?lite:gold);
 }
 P tip=e({0,length+8});gem(tip,5.5*b.sc,red);
 for(int k=-5;k<=5;k++){
 P q=e({k*1.3f+4*sinf(2*t+i),length+49-abs(k*1.51f)});
 line(tip,q,k%2?gold:ruby,1.3*m.sc);}
 }
 // carved phoenix feathers
 for(int i=0;i<4;i++){
 Mat u=b.sub({61.f+i*26,-61.f+i*8},.81f-i*.07f,.2*i);
 auto v=u.curve({{0,0},{24,-89},{177,-155},{227,-132},{169,-119},{123,-32},{0,0}});
 poly(v,C{91,24,16});path(v,gold,1.6*m.sc);
 for(int k=0;k<8;k++){auto line1=u.curve({{0,0},{48+k*8.f,-66+k*3.f},{156,-156+7*k},{227,-132}});path(line1,lite,.83*m.sc,.84);}
 gem(u({201,-128}),u.sc*6,ice);
 }
 for(int i=0;i<6;i++){
 float an=.36f*i;
 flower(b({33+117*sinf(an),-84*cosf(an)}),b.sc*(26+18*R(i+3)),t*.29f+i,.41f,.91,0,1,i%2?.58:.08,38*i);
 }}
 Mat g=m.sub({0,-192},amount);
 for(int j=0;j<7;j++){
 Mat h=g.sub({0,0},1,(j-3)*.128f);
 float len=158-abs(j-3)*19;
 auto v=h.curve({{0,0},{-6,-37},{-22,-74},{0,-len},{20,-63},{11,-55},{0,0}});
 poly(v,bronze);path(v,lite,g.sc*1.56);gem(h({0,-len}),g.sc*6,red);}
 flower(g({0,-67}),g.sc*51,t*.24,.1,.92,0,1,.33f);
}
void coronation(){
 float rel=t-at(528);
 float open=st(at(528),at(538)),turn=st(at(537),at(553)),royal=st(at(544),at(560)),crown=st(at(552),at(568)),still=st(at(575),at(592));
 float rise=st(at(565),at(583));
 P center={800+102*sinf(rel*.33f)*(1-still),476+57*cosf(.47f*rel)+42*crown};
 float sc=.83f+.28f*open+.35f*turn-.37f*royal-.19f*crown+.31f*still;
 Mat m{center,sc,.09f+.09f*cosf(.36f*rel)-.19f*royal+.14f*still};
 P sun=m({53,-16});float radius=324+96*open+83*royal+126*crown+92*still;
 C back=mix(C{17,6,26},night,rise);
 C fog=mix(C{126,21,24},jade,rise);
 sky(sun,back,fog,mix(C{255,81,9},C{108,190,184},rise),-44*rel,1.21,1.63);
 moon(sun,radius,lite*.85f,.045f+.44f*open-.42f*turn);
 glory(sun,radius*.81f,rel*.21f,.93,3,1,.29f);
 skies(at(529),(.79f+.21f*mid)*(1-still));
 for(int i=0;i<37;i++){
 float f=i/37.f;
 float an=f*tau+.19f*rel;
 float d=radius*(1.14f+.12f*sinf(f*7*tau+rel));
 float x=sin(an*7+rel)*.29f;
 P p=sun+polar(an,d);
 float r=(57+24*cosf(9*an+rel*.81f))*(.7+.141f*lo);
 if(p.x< -r||p.x>1600+r||p.y< -r||p.y>900+r)continue;
 flower(p,r,an,.41+x,.89,0,1,i%3?.21f:.62f,3*i);
 }
 for(int i=0;i<7;i++){
 float an=i*.89f-rel*.36f;
 P p=sun+P{(radius+50)*cosf(an),radius*.69f*sinf(an)};
 float theta=atan2f(.69f*cosf(an),-sinf(an))+pi;
 crane({p,.22f+.09f*sinf(an),theta},t*3.22+i,0,.48,true,(1-crown)*.84f);
 }
 tracers(sun,1200,rel*.67,.53f+.33f*hi,.91f);
 lamps(721,rel*.63,t*45,.66,54*sinf(rel),1.26);
 mother(m);
 crest(m,crown,.05f*sinf(rel*1.21));
 flower(pin(m),m.sc*(102+14*royal+7*lo),.18f*t+.46f*open,.31f+.16f*sinf(rel),.71f+.27f*turn,0,1,.08f);
 if(royal>.01){
 Mat x=m.sub({-32,158});
 for(int j:{-1,1})for(int k=0;k<7;k++){
 float h=(112+k*16)*royal;
 P prev;
 for(int i=0;i<=56;i++){
 float f=i/56.f;
 P p=x({j*(44+h*1.19f*f),7+h*(.21f+.46f*sinf(f*pi)-.31f*f)+9*sinf(2*t+f*7+k*.32f)});
 if(i)line(prev,p,gold,1.37*sc,royal*.85);
 if(i%3==0)dot(p,1.8f*sc,lite,royal);if(i==56){gem(p,4*sc,red,royal);line(p,p+P{1,9.f*sc},gold,1.4,royal);}
 prev=p;
 }}}
 if(rise>.001){
 for(int i=0;i<4;i++){
 float y=1053-rise*191+46*i;
 hills(rel*(54+i*38),y,201-17*i,652,mix(C{20,66,79},ink,i/3.f),jade*.66f,812+i*102,.81,0,i==2?42:0);}
 }
 petals(354,-rel*172,rel*76,-rel*.23f,1.46,.72f,.22f);
 dust(1820,-t*85,rel*71,.77f+.32f*hi,gold,rel*.077);
 glow(sun,1642,lite*(1.41f*bell(rel/.36f)));blm=.78f;
}
void epilogue(){
 float rel=t-at(592),gone=st(at(596),at(609)),land=st(at(598),at(610));
 float push=st(at(592),at(616));
 P sun={847-44*push,367-74*push};
 sky(sun,night,C{13,55,74},sunlight*(.72-.44*gone),t*9,.81,.86f);
 moon(sun,259+73*push,lite*.84f,.39f-.26f*gone);
 Mat m{{637-116*push,375-39*push},1.06f+push*.31f,.17f+.18f*gone};
 if(gone<1)mother(m,1-gone,gone);
 float y=633+58*push;
 for(int i=0;i<3;i++){
 hills(2318+rel*(6+i*9),y-38+i*45,251-59*i,756,mix(C{15,45,56},ink,i*.5f),jade*.33,449+i*191,.56f,0,i==1?28:0);}
 water(y+15,sun.x,jade*.34,rel*16,1,1);
 Mat b{{1090-251*push,746+77*push+4.7f*sinf(2.1f*t)},1.31f+.42f*push,.027f*sinf(1.67f*t)};
 auto hull=b.curve({{-184,-43},{-104,13},{95,15},{193,-55},{175,-21},{125,8},{105,9},{36,15},{-37,18},{-113,9},{-139,6},{-174,-17},{-184,-43}});
 poly(hull,ink);path(hull,lite,1.38);
 for(int i=0;i<5;i++){float f=fract(rel*.31f+i*.2);ring(b({0,10}),b.sc*(156+128*f),lite,.85,.57*(1-f),0,pi,.073);}
 Mat child=b.sub({4,-162},1.19f);
 boy(child);
 lantern(b({-103,-22}),22*b.sc);
 P flowerpos=mix(pin(m),child({0,26}),land)+P{107*sinf(pi*land),-138*sinf(pi*land)};
 float v=1-land;
 flower(flowerpos,96*v+child.sc*17*land,t*.26f+land*4,.28f+.61f*sinf(land*pi*3),.93,0,1,.1f);
 glow(flowerpos,163-49*land,red*.47);
 if(land>0&&land<1)for(int i=0;i<560;i++){
 float q=R(i+88);float f=max(0.f,land-.31f*q);
 P p=mix(pin(m),child({0,26}),f)+P{107*sinf(pi*f),-138*sinf(pi*f)}+polar(t+i,53*q);
 glow(p,1+R(i+29)*3,gold*(1-q)*sinf(land*pi));}
 dust(833,-rel*19,rel*21,.59f);
 petals(43,-rel*72,rel*52,rel*.11,1.2,.68);
}
