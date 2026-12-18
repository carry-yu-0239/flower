void waveformHills(float u,float drift,float base,float h,C col,float alpha,int key){
 if(alpha<.005f)return;
 for(int j=0;j<44;j++){
 float f=j/43.f;P prev;
 for(int i=0;i<=530;i++){
 float v=i/530.f,x=1600*v;
 float sc=(x+drift+f*131)/634;
 float n=ridge(sc,key)+.24f*sinf(v*9+t*.79f+f);
 float wave=(.42f+.31f*mid)*sinf(v*13-4*t+f*2)+.26f*cosf(v*7+t*.75f+f*2.2f)+.12f*sinf(19*v-2*t-3*f);
 float d=expf(-sq((v-.5f)/.29f));
 float b=mix(wave,n,u);
 P pt={x,base+f*h*.59f-h*(b*(1-.62f*f)+.26f*d)};
 if(i){
 float strength=(.59f+.37f*cosf(f*12+t*1.64+v*7))*alpha*(1-.83f*f);
 line(prev,pt,col,j%8==0?1.46:.75,strength,true);}
 prev=pt;
 }}
}
void transit(){
 float rel=t-at(296),into=st(at(296),at(300)),sweep=st(at(311),at(324)),shift=st(at(320),at(331)),release=st(at(327),at(337));
 P ctr={800+122*sinf(rel*.82f),450+39*sinf(rel*1.34f)};
 sky(ctr,C{1,4,13},C{9,32,51},C{9,51,82}*(.54f+lo*.76f),t*38,1.21,1.1);
 float rate=rel*.32f+.084f*lo;
 for(int i=0;i<27;i++){
 float u=fract((i+rel*4.54)/27);
 float a=s(.03,.24,u)*s(1,.67,u)*(.41f+.71f*on);
 float z=21+951*sq(u);
 float angle=i+1.34f*t;
 float asym=1-.57f*sweep;
 ring(ctr,z,(i%3?ice:red)*1.5f,(i%4?1.2:3)*(.76+.42*hi),a*(1-release),angle,angle+3.78,asym);
 if(i%3==0)for(int q=0;q<40;q++){
 float l=q*tau/40+rate;P v={cosf(l),sinf(l)*asym};line(ctr+v*z,ctr+v*z*(1.028f+.09f*lo),ice,1.56,a*(1-release),true);}
 }
 tracers(ctr,1300,rel*.91,(1-release)*(.54f+.44f*hi),.44f);
 signal((1-release),ctr.y,118+211*lo+36*hi,37+102*hi+67*sweep,rel*2.15f,.16f+.56f*on);
 float amp=(1-shift);
 if(amp>.001){
 boy({ctr+P{0,-88},1.31f*amp*(1+.1f*lo),.21f*sinf(t*2)},0,.76f*sinf(t*5));
 glow(ctr,240,ice*(.08f+.29f*on));
 }
 waveformHills(shift,rel*81,543,254,ice,sweep*.92,892);
 for(int i=0;i<18;i++){
 float y=R(i+3*int(t*12))*900;float x=R(i+11*int(t*8))*1600;
 line({x,y},{x+92+on*295,y},i%2?ice:red,1.36f+5*R(i+11),hi*on*.45f*(1-release),true);}
 dust(1100,-t*137,t*129,.92,ice,rel*.19);
 shake=(3+on*on*19+hi*7)*into*(1-release);aberr=1.3f+on*5;blm=1.13;
}
void crossing(){
 float rel=t-at(328),rise=st(at(328),at(344)),seek=st(at(342),at(363)),veil=st(at(360),at(378)),loss=st(at(376),at(392)),fire=st(at(381),at(399));
 float near=st(at(392),at(407)),returning=st(at(406),at(424));
 float drift=rel*45+seek*162;
 P mpos={1253-501*seek,336+44*cosf(rel*.46f)};
 C fog=mix(C{41,66,96},C{44,87,102},seek);
 fog=mix(fog,C{133,18,15},fire);
 C skyglow=mix(C{62,105,148},C{255,167,92},veil);
 sky(mpos,night,fog,skyglow*(.94+.18f*lo),drift*.51,1.16,1.43);
 float size=132+97*rise+88*seek+74*veil+18*sinf(t*.81f);
 moon(mpos,size,mix(C{138,202,243},gold,veil)*(.68f+.13f*lo),.035f+.31f*(1-seek)+.23f*fire,rise);
 ring(mpos,size+18,gold,1,seek*.7);ring(mpos,size+29,ice,1.3f,seek*.35);
 float apparition=st(at(351),at(365))*st(at(393),at(378));
 if(apparition>.001){
 Mat m{mpos+P{-85,11},.87f+.34f*veil,.1f+.16f*veil};
 mother(m,apparition,loss);
 flower(pin(m),93*apparition,.19f*t,.22f+.2f*sinf(t),.88,loss*1.84f,apparition);
 }
 float horizon=627+54*sinf(rel*.28)+141*near+135*returning;
 for(int i=0;i<4;i++){
 float f=i/3.f;
 float y=horizon-(1-f)*(182-69*veil);
 C back=mix(C{16,53,68},C{72,12,23},fire);
 C col=mix(back,ink,f);
 if(rise>.001)hills(drift*(.23f+f*.81f),y,(225-78*f)*(1+.11f*lo),689,col,fog*.39,6472+i*175,.87,0,0,rise);
 waveformHills(rise,drift*(.23f+f*.81f)+210,y+82,312-68*f,mix(ice,gold,veil),(.57f+.27f*hi)*(1-.7f*seek)*(.28f+rise*.53f),6472+i*175);
 }
 float rel2=t-at(296);
 if(rel<6){
 signal(st(at(340),at(328)),450,117+122*lo,74,rel2*2.15,.24);
 waveformHills(1,rel2*81,543,254,ice,.92*(1-rise),892);}
 if(horizon<900)water(horizon,mpos.x,fog*.21,drift*1.4f,1.19);
 float bx=155+1156*st(at(326),at(382)) +407*fire;
 float by=horizon+77+6*sinf(t*2.18f)+51*near;
 float sc=.33f+.71f*rise+.27f*seek;
 if(bx<1700){
 Mat b{{bx,by},sc,.028f*sinf(rel*2.27f)};
 auto hull=b.curve({{-184,-43},{-104,13},{95,15},{193,-55},{175,-21},{125,8},{105,9},{36,15},{-37,18},{-113,9},{-139,6},{-174,-17},{-184,-43}});
 poly(hull,ink);path(hull,lite,sc*1.37f);
 for(int i=0;i<6;i++){
 float f=fract(t*.44f+i*.16667f);ring({bx,by+12},sc*(144+121*f),lite,.77,.74*(1-f),0,pi,.079);}
 float age=st(at(336),at(380));
 boy(b.sub({22,-139-34*age},1),age);
 float call=win(at(345),at(391),5);
 if(call>.001){
 vector<P>v; P first=b({22,-118-34*age}),last=mpos+P{-230,-98};
 for(int i=0;i<=144;i++){
 float f=i/144.f;
 P p=mix(first,last,f)+P{72*sinf(f*15-t*2),126*sinf(f*8.1f+t*1.64f)+81}*(sinf(f*pi));
 v.push_back(p);}
 float power=call*(1-loss*.5f);
 silk(v,4*power,power,8);
 for(int j=0;j<170;j++){
 float f=fract(R(j+444)+t*.12f);
 P p=v[int(f*144)]+polar(j+t,R(j+91)*(7+118*loss));
 glow(p,1.6f+3*R(j+232),gold*(power*.9));}
 }
 lantern(b({-105,-26}),19*sc);
 }
 if(rel<23)birds(1760-135*rel,283+72*sinf(rel*.55),-642,t,23,lite*.78);
 if(t>187)petals(284,-91*t,-162*t,-rel*.15,1.14,st(187,200),.34);
 dust(1200,-t*76,t*48,.83f+lo*.31f,mix(ice,gold,seek));
 if(fire>.001){
 flame(997,fire*(829+74*lo),212,fire*(.87f-.52f*returning));
 embers(2630,rel*248,fire*1.36f,-210,lite);}
 float av=st(at(386),at(395));
 if(av>.001){
 float x=130+near*1086-372*returning,y=769-345*av-104*near+98*sinf(t*1.18f);
 float tail=st(at(391),at(414));
 float size=av*(.92f+near*.73f+returning*.94f);
 float bank=-.45f+.32f*near-.26f*returning;
 for(int i=0;i<15;i++){
 float f=i/14.f;
 vector<P>v;
 for(int j=0;j<=138;j++){
 float u=j/138.f;
 float dx=u*(633+391*f)*size;
 float dy=powf(u,.79f)*size*((f-.5f)*461+98*sinf(10*u-t*2+i*.19f)+34*cosf(16*u-t*4+i*.38f));
 v.push_back(P{x,y}+P{-dx,dy}.rot(bank-returning*1.18f));}
 silk(v,(2+9*f)*size,tail*.79f,i+1,i%3?vermilion:gold);}
 crane({{x,y},size,bank},t*3.86,returning,.96,true);
 tracers({x,y},1120,t*.79,(.4f+.47f*lo)*tail,.8);
 }
 glow({800,450},1540,lite*(bell((t-at(328))/.22f)*.91+bell((t-at(424))/.36f)*1.27));
}
