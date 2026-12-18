constexpr C jade{23,77,91},night{2,6,16},sunlight{116,195,182},vermilion{217,38,12};
void tracers(P p,float radius,float time,float a,float fury=0){
 if(a<=.001)return;
 for(int i=0;i<750;i++){
 float u=fract(time*(.24f+.21f*R(i+95))+R(i+3134));float q=u*u;
 float an=i*2.39996f+time*(.15f+.13f*r(i+63))+.45f*u;
 float len=radius*(.37f+R(i+108));
 float angle=an-fury*(.8f+.23f*R(i+36))*(1-u);
 P b=p+polar(angle,q*len);float d=u*(.035f+.048f*R(i+40))*(1+.5f*kick);
 P c=p+polar(angle-.4f*fury*d,max(0.f,q-d)*len);
 C col=mix(gold,ivory,R(i+44));
 float op=a*s(1,.73,u)*u;
 line(c,b,col,.61f+R(i+12)*1.12f,op*.78,true);glow(b,1+4*R(i+47),col*op*2);}
}
void signal(float intensity,float y,float strength,float spread,float freq,float redshift,float dx=0){
 if(intensity<.002)return;
 float waveAmt=lo*.45f+hi*.35f+on*.26f;
 for(int j=-22;j<=22;j++){
 P prev;float f=j/22.f;float w=1-abs(f);
 for(float x=-5;x<1610;x+=4){
 float u=(x-800)/800;
 float g=fract((u-freq*.42+dx)*.68f+.5f)-.5f;
 float ecg=.21f*bell((g+.092f)*43)-.29f*bell((g+.035f)*112)+1.01f*bell(g*93)-.63f*bell((g-.028f)*66)+.13f*bell((g-.12f)*34);
 float noisev=sin(u*8-t*3+f*1.3f)+.49f*sin(u*14+t*2-f*2.6f);
 float wave=ecg*strength+noisev*spread*(.16f+.84f*abs(f))*(1+.45f*waveAmt);
 wave+=w*6*sinf(x*.1f+3*t+f)*waveAmt;
 P q={x,y-wave+f*spread*.72f};
 C col=mix(ice,red,redshift);if(!j)col=mix(ivory,lite,redshift);
 float op=intensity*(j==0?1:.14f+.13f*w);
 if(x> -5)line(prev,q,col,!j?2.5f:1,op,true);
 if(j%7==0&&int(x)%3==0)glow(q,13,col*(.26f*op));
 prev=q;}}
}
void intro(){
 float first=at(0);
 P ctr{800,450};float z=st(8.7,first+.1);
 float zoom=1+.24f*st(-1,10)+4.18f*powf(z,2);
 float turn=-.052f+.23f*st(0,9)+.54f*z;
 P hole=mix(P{440,338},ctr,st(5,12.7));
 Mat m{hole-P{-143,-86}.rot(turn)*(1.19f*zoom),1.19f*zoom,turn};
 P sun=m({161,-12});float beatIn=st(first,14);
 float out=st(21.5,at(32));
 if(t<first){
 sky(sun,night,jade*.72,sunlight,t*10);
 moon(sun,238*m.sc,lite*.87);
 ring(sun,247*m.sc,lite,1,.75);ring(sun,263*m.sc,gold,.75,.66);
 mother(m);boy(m.sub({319,179},1.39f,-turn));
 }else{
 sky(ctr,night*.58,C{19,7,21},mix(C{84,7,9},sunlight*.42,out),-t*38,1.3);
 }
 float rel=t-first;
 if(rel<4.9){
 float lift=st(first,first+5);
 float size=105*m.sc*(1-.42f*lift+.042f*kick);
 flower(hole,size,.3f+.075f*t+z*.79f+lift*2.6f,.32f-.32f*z+.41f*lift,.28f+.72f*st(.4,6.4),lift*1.54f);
 }
 dust(860,t*-27,t*31,1-z*.46f,gold,-z*.43f);
 petals(68,t*-83,t*53,-t*.12,1.3+z*1.5,.83);
 if(rel>0){
 float stop=st(at(32),at(30));
 float sg=st(12.9,16.7)*stop;
 float w=st(22,27.7);
 tracers(ctr,1010+220*kick,rel,st(12.6,13.4)*(.96f-.58f*sg)*stop,1-w);
 for(int i=0;i<10;i++){
 float u=fract((beat-i*2)/20);
 float radius=(32+1130*u*u);
 ring(ctr,radius,i%2?red:gold,1.2+lo,sg*(1-u)*.76);
 if(i%2==0)ring(ctr,radius+7,gold,.67,sg*(1-u)*.51);}
 signal(sg,450,148+lo*126,26+lo*50+hi*37+113*w,rel*1.25,1);
 float grow=st(14,22.6)*(1-w);
 if(grow>.001){
 float size=65+lo*23+on*15+36*grow;
 glow(ctr,size*3,red*(.54f+kick)*grow);
 flower(ctr,size,t*.54,1.05f*sinf(t*1.3f),.28f+lo*.45f,grow*.015,grow);
 }
 for(int i=0;i<11;i++){
 float f=i/10.f;vector<P> pathv;
 for(int j=0;j<=132;j++){
 float u=j/132.f;float q=u*13-t*3.7+i*.32;
 pathv.push_back({-40+1680*u,450+(57+156*f)*sinf(q)+120*sinf(3*u+t*.95f+i*.32f)});
 }
 silk(pathv,10+16*f,st(20.6,25.6)*stop*(.3f+.7f*f),i,i%3?red:gold);
 }
 if(w>0){
 P p={-150+890*w,448+24*sinf(t*3)};
 crane({p,1.17f*w,-.15f*(1-w)},(t-28)*3.24f,0,0,true,w);
 }
 shake=hi*6*win(12.6,28.1,.3)*on;aberr=2*snap;
 }
 float flash=bell((t-first)/.138f);glow(ctr,1750,lite*flash*1.8);
}
void birds(float x,float y,float w,float f,int count,C col){
 for(int i=0;i<count;i++){
 float u=i/float(count),a=(i%2?1:-1);
 P b={x-w*u,y+a*w*u*.22f+27*sinf(i+f)+38*r(i+18)};
 float h=(5+14*R(670+i))*(1-.45*u);
 for(int j:{-1,1}){
 float c=sinf(4*f+i*2.6f);
 P l=b+P{.45f*h*j,-h*(.24f+c*.54f)};
 P k=l+P{.58f*h*j,h*.55f*cosf(4*f+i*2.6f)};line(b,l,col,h*.13);line(l,k,col,h*.08);}
 }}
void voyage(){
 float a=t-at(32),lift=st(at(54),at(72)),dusk=st(at(60),at(93)),flight=st(at(88),at(115)),sea=st(68,79),city=st(at(158),at(184)),burn=st(94,106);
 float drift=a*57+sq(st(38,53))*311+st(77,92)*536;
 float up=lift*350+flight*537;
 float plunge=st(31,40)*st(50,43);
 P sun={1185-a*9+flight*136,313+up*.36f-plunge*99-285*flight-48*sea+80*burn};
 float rad=161+63*lift+132*flight+48*sinf(a*.33)+56*sea+4*kick;
 C top=mix(night,C{21,9,36},dusk),fog=mix(jade,C{159,55,62},dusk);
 fog=mix(fog,C{13,69,85},flight);fog=mix(fog,C{192,34,13},burn);
 C light=mix(sunlight,C{248,127,63},dusk);
 light=mix(light,C{98,136,183},flight);light=mix(light,vermilion,burn);
 sky(sun,top,fog,light*(.93+.15*lo),drift*.18,1+.28*flight,1+.88*flight);
 float eclipse=st(56,65)*st(87,79);
 float phase=.017f+.3f*st(33,52)+.32f*eclipse+.15f*burn;
 C mcolor=mix(lite,C{255,109,32},dusk);mcolor=mix(mcolor,C{108,183,213},flight);mcolor=mix(mcolor,red,burn);
 moon(sun,rad,mcolor,1.04f-phase);
 ring(sun,rad+17,mcolor,1,.49);ring(sun,rad+24,mcolor,.69,.36);
 for(int j=0;j<6;j++){
 float v=fract(t*.023+j*.167f);
 ring(sun,rad+37+v*460,mcolor,.71f,flight*(1-v)*.52f,2.27f+v,5.35f+v);
 }
 float ease=st(73,61);
 if(ease>0)for(int i=0;i<5;i++){
 float f=i/4.f;
 float y=386+71*i+up*(.78f+.74f*f)-plunge*(124+109*f)+22*sinf(a*.31+i*.39);
 C base=mix(C{46,111,122},ink,f);
 base=mix(base,C{66,19,44}*(1.1f-f*.94f),dusk);
 hills(drift*(.27f+i*.39f),y,420-i*64,635+i*21,base,mix(C{22,58,68},C{102,28,11},dusk),6723+87*i,.72,i>2?14:0,i==3?36:i==4?59:0);
 }
 if(t>46&&t<68)birds((t-46)*150-140,327+116*sinf(a*.5),702,t,31,C{37,16,31});
 float hy=682+up*.7f-plunge*187-704*sea+53*sinf(a*.23);
 if(t>65)for(int i=0;i<4;i++){
 float y=hy-(3-i)*35;
 hills(drift*(.3f+i*.29f),y+330*(1-sea),130-i*19,650,C{14,33,47}*(1.2f-.25f*i),fog*.29,1528+i*368,.63);
 if(t>88)skyline(drift*(.3f+i*.29f),hy,139+i*109,18+i*15,723+i*938,mix(C{19,38,57},ink,i/3.f),mix(lite,red,burn*.64f),st(89+i*.84,100+i));
 }
 if(hy<900){
 water(hy,sun.x,fog*.39,drift,1+lo*.42,1.25);
 if(t<52){
 float bx=2020-(t-29)*157;float by=hy+75+40*plunge;
 vessel({{bx,by+4*sinf(t*2.8f)},.89f+plunge*.31f,.047f*sinf(t*1.73f)});}
 }
 float close=st(40,46)*st(55,48),rear=st(55,64)*st(91,84);
 float aim=st(59,74),dive=st(73,82)*st(94,85);
 float retreat=st(92,102);
 float flap=(t-28)*3.24f-.62f*max(0.f,t-46)+1.24f*max(0.f,t-80);
 float x=754+116*sinf(a*.38f)+170*plunge-314*close+195*sinf(a*.54f)*dive+188*rear*sinf(a*.61f)+1120*retreat;
 float y=364+109*sinf(a*.41f)+15*sinf(flap-.9f)+61*plunge+61*dive-130*burn;
 float sz=1.13f+.26f*sinf(a*.52f)-.56f*plunge+1.09f*close+.26f*rear-.39f*aim+.24f*dive;
 float bank=.09f*sinf(a*1.29f)+rear*.31f*sinf(a*.86)-.27*close+.18f*dive;
 if(t<104){
 float fl=win(50,69,6);
 if(fl>.01)for(int i=0;i<6;i++)
 crane({{x-144-137.f*i,y-41+(i%2?1:-1)*(76.f+i*19)+23*sinf(flap+i)},(.3f-.033f*i)*fl,bank},flap+i, rear,0,false);
 crane({{x,y},sz,bank},flap,rear,0,true);
 }
 float stream=win(42,69,6)+win(74,98,6);
 if(stream>.005){
 for(int i=0;i<32;i++){
 float j=i/31.f;P prev;
 for(int k=0;k<=180;k++){
 float u=k/180.f;
 P pt={-90+1790*u,581+sin(u*7+t*.62f+j*.66f)*73+sin(u*11+1.2f*t+j)*43+92*j+98*sinf(u*3+1.3f*t)};
 if(k)line(prev,pt,j<.55?gold:ice,.62f,stream*(.05+.24*sq(cosf(u*10+2*t+j*7)))*sq(cosf(u*3.14)),true);
 prev=pt;
 }}}
 float lamp=win(47,78,10);
 if(lamp>.001)lamps(930,(t-52)*.82,t*48,lamp*1.16,155*sinf(t*.38),1+.22f*lo);
 if(t<58){
 float q=st(28,52);
 hills((t-28)*352,1130+420*lift+65*sinf(t*.72),673,882,ink,C{0,5,9},249,.28,91);
 }
 if(t>=81){
 float power=st(81,102);tracers({810,565},1185,t*.76,power*.61,.4f);
 petals(268,-215*t,-117*t,.19*t,1.51,power,.47);
 }
 dust(1220,-t*83,t*(32+burn*3),.76f+.4f*lo,mix(gold,red,burn*.45));
 float f=bell((t-at(32))/.29f);glow({800,427},1800,lite*(.98f*f));
 if(t>101){float amp=st(101,at(192));glow({800,445},1630,red*(amp*1.43));}
}
