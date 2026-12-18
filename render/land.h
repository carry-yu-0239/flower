void pine(P p,float h,C col,float lean=0){
 P last=p;
 for(int i=1;i<=12;i++){
 float u=i/12.f;
 P q=p+P{lean*u*h+sinf(u*6)*.046f*h,-u*h};
 line(last,q,col,max(.8f,h*.048f*(1-u*.78f)));
 if(i>=4){
 for(int j:{-1,1}){float len=(.085f+.3f*(1-u))*h*(.35f+R(i*36+j));
 P v=q+P{j*len,(-.07f-.08f*r(i+3))*h};
 line(q,v,col,max(.8f,h*.018f));
 for(int k=0;k<9;k++){
 P a=v+P{r(i*36+k)*len*.63f,-.035f*h*R(i+k*71)};
 float b=h*.056f*(.5f+R(i*53+k));
 dot(a,b,col,1,b*.55f);}
 }}
 last=q;
 }}
void house(P p,float w,int floors,C base,float lit,int seed){
 if(w<2||p.x< -w||p.x>1600+w)return;
 float h=w*.20f;float y=p.y;
 for(int l=0;l<floors;l++){
 float b=w*(1-l*.07f)*.5f,u=b*.65f;
 poly({{p.x-u,y},{p.x-u,y-h},{p.x+u,y-h},{p.x+u,y}},base);
 for(int i=-4;i<=4;i++){
 float x=p.x+u*i*.21f;
 C window=gold*(lit*(.61f+.38f*sinf(i*6+seed+t*3.2f)+.41f*R(seed+4*i)));
 if(R(i+seed+l*9)>.29){
 line({x,y-h*.75f},{x,y-h*.16f},window,u*.145f);glow({x,y-.43f*h},u*.28,window*.62);}
 line({x-u*.1f,y},{x-u*.1f,y-h},base*.73,u*.04);}
 y-=h;
 vector<P>v;
 for(int i=-12;i<=12;i++){
 float f=i/12.f;v.push_back({p.x+b*f,y-w*.085f*sq(f*f)});}
 float cap=l==floors-1&&floors>1?1:0;
 for(int i=12;i>=-12;i--){
 float f=i/12.f;v.push_back({p.x+b*f,y-w*(.073f+.096f*sq(1-fabsf(f))+.058*sq(sq(f))+.11f*cap*sq(1-fabsf(f)))});}
 poly(v,base*.61f);path(v,mix(gold,base,.48f),max(.63f,w*.009f),.79);
 if(w>35)for(int i=0;i<24;i++)line(v[i],v[49-i],gold,.55,.3);
 for(int j:{-1,1}){P x={p.x+j*b*.86f,y+h*.13f};
 dot(x,w*.025f,red*lit,1,w*.043f);glow(x,w*.12,red*lit*.82);}
 y-=w*.124f;
 if(cap){line({p.x,y},{p.x,y-w*.36f},base,w*.016f);dot({p.x,y-w*.25f},w*.027f,gold);}
 }}
float ridge(float x,int seed){
 return .44f*noise(x*.83,seed)+.30f*noise(x*2.71,seed+617)+.19f*noise(x*6,seed+421)+.071f*noise(x*15,seed+267)+.036f*noise(x*43,seed+3)+.015f*noise(x*110,seed+133)+.007f*noise(x*367,seed+79);
}
void hills(float drift,float y,float amp,float width,C base,C fog,int seed,float light=.4f,float trees=0,float houses=0,float op=1){
 if(op<.005||y-amp>920)return;
 auto top=[&](float x){return y-amp*ridge((x+drift)/width,seed);};
 vector<P>v;v.reserve(1000);
 for(float x=-8;x<=1608;x+=2)v.push_back({x,top(x)});
 v.push_back({1608,1220});v.push_back({-8,1220});
 float inv=1.f/(amp+20);
 fill(v,[&](float x,float h){
 float g=(h-y)*inv;
 Tex z=T((x+drift)*1.43f+g*61,h*.61f);
 float b=(.4f*z.a+.21f*z.b);
 return base*(1+.27f*b)+fog*(sat(.26f+.87f*g+.12f*b)+.13f*max(0.f,b));},op);
 for(int i=1;i<v.size()-2;i++){
 float g=(.5f+.37f*sinf((i*2+drift)*.062f)+.17f*sinf(i*1.45f+drift*.725f));
 line(v[i-1],v[i],lite,.93f,op*light*g);
 }
 for(int i=floorf(drift/6);i<(drift+1604)/6;i++){
 float x=i*6-drift,y=top(x);
 if(R(i+seed)>.52f){
 float h=amp*(.06f+.41f*R(i+71));
 line({x,y},{x-h*.26f,y+h},lite,.51,op*R(i+183)*light*.23);
 }}
 if(trees>0)for(int i=floorf(drift/14)-6;i<(drift+1740)/14;i++){
 float x=i*14-drift;float h=trees*sq(R(i+665+seed));if(h>3)pine({x,top(x)+4},h,base*.71,.21f*r(i+34));}
 if(houses>0)for(int i=floorf(drift/houses)-3;i<(drift+1800)/houses;i++){
 float x=i*houses-drift;if(R(i+601+seed)<.23)continue;
 int n=R(seed+17049+i)<.086f?5:1;
 house({x,top(x)+.068f*houses},houses*(n==5?1.52f:.61f+.49f*R(i+8)),n,base*.77,1.24f,i+seed);}
}
void skyline(float offset,float y,float high,float width,int seed,C base,C lit,float lift){
 for(int i=floorf(offset/width)-2;i<(offset+1650)/width+1;i++){
 int n=i+seed;float w=width*(.44f+.57f*R(n));
 float x=i*width-offset;
 float h=high*(.23f+.77f*R(n+314))*s(R(n+617)*.34f,1.f,lift);
 if(h<1)continue;
 C col=base*(.63f+.42f*R(n+74));
 poly({{x,y},{x,y-h},{x+w,y-h},{x+w,y}},col);
 poly({{x,y},{x,y-h},{x+w*.24f,y-h},{x+w*.24f,y}},col*.52);
 line({x,y-h},{x+w,y-h},lit,.9,.74);
 line({x+w,y-h},{x+w,y},lit,.85,.56);
 for(int j=0;j<6;j++)for(int k=1;k<h/(width*.19f);k++){
 if(R(n*789+j*178+k)>.36f+.36f*R(n+71))continue;
 P a={x+w*(.051f+j*.16f),y-h+k*width*.19f};
 C cc=lit*(.36f+.76f*R(n*41+k*8+j)+.17f*sinf(t*2.2+j+n+k));
 line(a,a+P{w*.089f,0},cc,width*.079);
 if(w>28)glow(a,w*.20,cc*.27);
 }
 if(R(n+889)>.48){
 P top={x+w*.45f,y-h-w*.54f};line(top,{top.x,y-h},base,w*.023);
 glow(top,w*.1+1,red*(1+.78*sinf(t*3+n)));}}
}
void water(float horizon,float xlight,C color,float wind,float ripple=1,float lit=1){
 int y0=clamp(int(S*horizon),0,H-1);
 for(int y=y0+1;y<H;y++){
 float f=(y-y0)/(H-y0+.1f);float z=.12f+.88f*f;
 float v=120*logf(z)+t*25;
 float d=6*sinf((y-y0)*.36+t*2.35)+3*sinf(y*1.168+t*3);
 float k=(t*13+sin(v*.18)*12);
 for(int x=0;x<W;x++){
 float u=x/S;
 Tex b=T(u*.66f/z+wind+k,v*2+5*d);
 float delta=(b.a*2+d)*z*ripple;
 int i=clamp(int(y0-(y-y0)*.91f+delta*S*3),0,y0);
 int j=clamp(int(x+S*(b.b*7+d*3)*z*ripple),0,W-1);
 C ref=pic[i][j];
 float g=sat(1-fabsf(u-xlight+delta*4)/(101+175*z));
 float l=(.13f+.36f*z)*sat((b.b+delta*.035f-.75f)*3);
 pic[y][x]=ref*(.78f-.42f*f)+color*(.42f+.11f*b.a)+lite*((l*g*g*1.9f+.11f*l)*lit);
 }}
 for(int i=0;i<2200;i++){
 float f=sq(R(i+155)),x=-40+1680*fract(R(i+331)-wind*.00021f);
 float g=1-fabsf(x-xlight)/420;
 P v={x,horizon+(900-horizon)*f};
 float a=lit*(.51f+.47f*sinf(i+t*3))*(.14f+sq(sat(g)));
 line(v,v+P{(2+41*f)*R(i+6653),0},lite,.5f+1.3f*f,a,true);}
}
void vessel(Mat m){
 float sc=m.sc;
 auto hull=m.curve({{-131,-27},{-73,3},{80,-2},{145,-31},{128,-11},{103,-2},{79,2},{12,8},{-64,8},{-91,1},{-113,-5},{-122,-17},{-131,-27}});
 poly(hull,ink);path(hull,gold,1.32*sc);
 auto hut=m.curve({{-75,-10},{-74,-79},{-30,-65},{28,-62},{58,-62},{62,-39},{68,-14}});
 poly(hut,C{24,15,18});path(hut,gold,sc);
 for(int i=0;i<12;i++){
 float d=i*6;path(m.curve({{-64+d,-13},{-60+d,-51},{-55+d,-60},{-41+d,-61}}),gold,.7*sc,.7);}
 poly(m.curve({{12,-13},{17,-74},{50,-69},{58,-14}}),ink);
 P lamp=m({20,-36});dot(lamp,7*sc,gold*1.6,1,11*sc);glow(lamp,48*sc,red*.67);
 dot(m({90,-57}),7*sc,ink);poly({m({67,-18}),m({80,-53}),m({92,-56}),m({99,-19})},ink);
 poly({m({70,-58}),m({90,-69}),m({110,-57})},ink);
 line(m({87,-37}),m({197,-51}),ink,sc*1.8);line(m({197,-51}),m({184,14}),lite,sc*.53);
 for(int i=0;i<5;i++){float f=fract(t*.52+i*.2);ring(m({0,4}),sc*(141+86*f),lite,.84,.61*(1-f),0,pi,.083);}
}
void lantern(P p,float w,float a=1,float an=0){
 if(w<2.7f){glow(p,w*2,gold*a*2);return;}
 Mat m{p,w,an};P A=m({-.47,-.82}),B=m({.47,-.82}),D=m({-.34,.55}),E=m({.34,.55}),F=m({-.07,-.74}),G=m({-.04,.64});
 C l=gold*1.64,top{214,35,13};
 tri(A,F,D,top,red,l,a);tri(D,F,G,l,red,l,a);tri(G,F,E,gold*2,top,l,a);tri(E,F,B,l,top,top*.59,a);
 line(D,G,ink,w*.057,a);line(E,G,ink,w*.057,a);
 glow(p,w*2.85,red*.61*a);glow(m({0,.34}),w*.74f,l*a);
 if(w>14)for(int i=0;i<6;i++)line(m({-.46f+i*.16f,-.81f}),m({-.32f+i*.115f,.55}),gold,w*.018f,a*.44);
}
void lamps(int n,float dist,float rise,float a,float sway=0,float scale=1){
 for(int i=0;i<n;i++){
 float z=fract(R(i+392)-dist*.07f);float d=1/(z+.055f);
 float x=800+(r(i+3334)*893+34*sinf(i*1.47f+t*.62f)+sway)*d;
 float y=465+(1160*fract(R(i+8582)-rise*(.75f+R(i+54))/1160)-580)*d;
 if(x<-180||x>1780||y< -196||y>1150)continue;
 lantern({x,y},(1+9*R(i+38))*d*scale,a*s(0,.09,z)*s(1,.81,z),.13f*sinf(t*1.7+i));}}
