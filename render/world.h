#include "core.h"
void sky(P sun,C dark,C fog,C light,float drift=0,float clouds=1,float stars=1,float depth=1){
 for(int y=0;y<H;y++){
 float v=y/S,dy=(v-sun.y)/625,sy=v*.97f/depth+11*t;
 float wind=drift+9*t+26*sinf(v*.012+t*.19);
 for(int x=0;x<W;x++){
 float u=x/S,dx=(u-sun.x)/820;
 Tex n=T(u*.82f/depth+wind,sy);
 Tex z=T(u*.51f+wind*.7f,v*1.82f-t*8+n.a*63);
 float f=1/(1+dx*dx*2+dy*dy*2),d=(n.a*.57f+z.b*.48f+z.a*.28f)*clouds;
 float h=sat((v+120)/1040.f+d*.10f);
 float m=sat(f+d*.08f);
 C c=dark+fog*(h*h+.16f*max(0.f,d+.15f)*(.3f+.7f*f))+light*(m*m*m*.72f);
 pic[y][x]=c*(1+.035f*n.b+.035f*z.b);
 }}
 for(int i=0;i<2400&&stars>0;i++){
 float sc=R(i+321);P p={-10+1620*fract(R(i+23337)-(drift*.08f+t*1.7f)*(.6f+sc)/1620),900*R(i+1642)};
 float b=stars*(.44f+.41f*sinf(i*5+t*(1+sc*2)))*sq(sc);
 if(i%90==0)star(p,2+sc*3,ivory,b);else glow(p,1+sc*1.45,lite*b);
 }}
void moon(P p,float rad,C base,float phase=0,float a=1){
 if(a<=0||rad<.4)return;
 glow(p,rad*2.6,base*(.14f*a));
 int y0=max(0,int((p.y-rad)*S)),y1=min(H,int((p.y+rad)*S+1));
 float dx=phase*rad*.81f,dy=-phase*rad*.35f;
 for(int y=y0;y<y1;y++){
 float v=y/S-p.y;float w=sqrtf(max(0.f,rad*rad-v*v));
 for(int x=max(0,int((p.x-w)*S));x<min(W,int((p.x+w)*S+1));x++){
 float u=x/S-p.x;Tex n=T(1071+u*455/rad,63+v*455/rad);
 float m=(u*u+v*v)/(rad*rad);
 float shade=.89f+.12f*n.a+.08f*n.b+.06f*T(u*4,v*4).a+.4f*m-.17f*v/rad;
 float c=phase<.001f?1:s(-2,2,(sq(u-dx)+sq(v-dy)-sq(rad*.968f))/rad);
 paint(pic[y][x],mix(ink+C{6,12,22}*(.74f+.14f*n.a),base*shade,c),a*sat((1-m)*rad*.5f));}}
 ring(p,rad,base*1.5,1.55,a);ring(p,rad+5.5,base,.65,a*.7);
}
void dust(int n,float drift,float rise,float powr=1,C col=gold,float spiral=0){
 for(int i=0;i<n;i++){
 float z=R(i+9535),f=.16f+1.9f*z*z;
 float b=powr*(.48f+.47f*sinf(t*(1.8f+2*z)+i*3.1f))*min(1.f,.24f+f*.44f);
 float x=1960*fract(R(i+33147)+f*drift/1960)-180+65*sinf(i+t*.75f);
 float y=1240*fract(R(i+53147)-f*rise/1240)-170+47*cosf(t*.62+i);
 P p=P{800,450}+(P{x-800,y-450}).rot(spiral*f);
 float w=.8f+2.2f*f;
 if(i%41==1)glow(p,w*6,col*(b*.24f));else{
 glow(p,w,col*(b*2));if(z>.71)glow(p,w*3,col*(b*.34));
 if(i%23==0)star(p,5*f,col,b);
 }}}
void silk(vector<P>v,float width,float a=1,int seed=0,C base=red){
 P dir,prev[13];C before[13];int n=v.size();
 for(int i=0;i<n;i++){
 float u=i/(n-1.f),q=t*3-u*16+seed;
 dir=(v[min(i+1,n-1)]-v[max(i-1,0)]).unit().perp();
 float w=width*(.35f+.65f*sqrtf(u))*(.24f+.76f*fabsf(sinf(q*.58f)))*(1-.78f*sq(u*u));
 P last;C lc;
 for(int j=0;j<=12;j++){
 float f=(j-6)/6.f;
 P p=v[i]+dir*(w*f);
 C c=base*(.49f+.30f*cosf(q+f*2)+.25f*cosf(q*.38f)+.14f*f);
 if(j==1||j==11)c+=gold*.53;
 if(j==6)c+=red*.22;
 if(i&&j){tri(prev[j-1],last,p,before[j-1],lc,c,a);tri(prev[j-1],p,prev[j],before[j-1],c,before[j],a);}
 if(i&&(j==12||j==0||j==4))line(prev[j],p,j==4?red:gold,1.15,a*.84,true);
 if(j){prev[j-1]=last;before[j-1]=lc;}last=p;lc=c;
 }prev[12]=last;before[12]=lc;
 }}
void scarf(P p,float w,float len,float ang,float a=1,int seed=0){
 vector<P>v;
 for(int i=0;i<=120;i++){float u=i/120.f;
 v.push_back(p+P{-u*len+u*len*.035f*sinf(u*16-2.8*t),len*sqrtf(u)*(.092f*sinf(9*u-2.4*t+seed)+.044f*sinf(17*u-3*t+seed)+.024f*sinf(5*u-5*t+seed))}.rot(ang));}
 silk(v,w,a,seed);
}
void petals(int n,float travel,float fall,float spin,float sz=1,float a=1,float heat=0){
 for(int i=0;i<n;i++){
 float z=.2f+2*sq(R(i+456));float g=R(i+254);
 float x=2600*fract(R(i+323)+z*travel/2600)-500+110*sinf(i+t*.78f);
 float y=2000*fract(R(i+4555)+z*fall/2000)-550+87*cosf(t*.76f+i*4);
 P p=P{800,450}+(P{x-800,y-450}).rot(spin*(.7f+.25f*z));
 float rad=(2+12*g*g)*z*sz;
 if(p.x<-rad*2||p.x>1600+2*rad||p.y< -rad*2||p.y>900+rad*2)continue;
 float an=i+spin+t*(.68f+R(i+344))+.55f*sinf(t*2+i);
 P ax=polar(an,rad),ay=ax.perp()*(.06f+.56f*sinf(i+t*(1+z)));
 C c=mix(red,gold,heat*.56f+.32f*g)*(1.2+.5*sinf(i+t*3));
 P u=p-ax,d=p+ax*.14+ay,h=p+ax,b=p+ax*.13-ay*.58f;
 tri(u,d,p,c*.37,c,c*.83,a);tri(p,d,h,c*.83,c,c*1.34,a);tri(u,b,h,c*.37,ruby,c*1.34,a);
 line(d,h,lite,rad*.054+.55,a*.87);if(g>.82)glow(h,rad*1.6,c*.23*a);
 }}
struct V3{
 float x,y,z;
 V3 operator+(V3 o)const{return{x+o.x,y+o.y,z+o.z};}
 V3 operator*(float f)const{return{x*f,y*f,z*f};}
 V3 rx(float a)const{return{x,y*cosf(a)-z*sinf(a),z*cosf(a)+y*sinf(a)};}
 V3 rz(float a)const{return{x*cosf(a)-y*sinf(a),x*sinf(a)+y*cosf(a),z};}
};
void flower(P o,float rad,float spin,float tilt,float open,float burst=0,float opacity=1,float warm=0,int seed=12){
 if(rad<=1||opacity<.005)return;
 auto project=[&](V3 p){return o+P{p.x,p.y}*(rad/max(.5f,1-p.z*.22f));};
 bool tiny=rad<72; int layers=tiny?3:5;
 for(int l=0;l<layers;l++){
 int count=(tiny?9:13)-l;float size=1-.147f*l;
 vector<pair<float,int>> ord;
 for(int i=0;i<count;i++)ord.push_back({sinf(i*tau/count+spin+l*1.716f)*sinf(tilt),i});
 sort(ord.begin(),ord.end());
 for(auto [idx,i]:ord){
 int key=seed+l*137+i*37;
 float angle=i*tau/count+spin+l*1.716f+.055f*r(key);
 float loose=max(0.f,burst*1.6f-.33f*R(key+19)-l*.08f);
 float op=opacity*s(2.1f,1.3f,loose);
 if(op<.005)continue;
 float bloom=s(-.12f+.12f*l,.8f+.055f*l,open+.09f*r(key+14));
 float beta=1.18f*(1-bloom)+.09f*l-.12f+.065f*sinf(t*1.8f+i+l)+.07f*r(key+65);
 float leng=size*(1+.1f*r(key+4));
 C col=mix(red,C{255,119,52},warm)*(.82f+.23f*r(key+94)+.1f*l);
 int M=tiny?10:rad<200?18:36, N=tiny?7:rad<200?10:19;P ps[40];C cs[40];
 float turn=r(key+6)*loose*6,up=r(key+7)*loose*3.2f;
 V3 origin=V3{loose*(1+2*R(key+2)),loose*.8f*r(key+5),loose*r(key+3)*2}.rz(angle);
 auto point=[&](float u,float f){
 float lip=(.06f*sinf(8*f+i)+.024f*sinf(21*f+i+t)+.02f*sinf(13*f+3*l))*(u*u*u);
 float X=.055f+u*(.93f-.20f*f*f)+lip;
 float Y=f*(.028f+.415f*sqrtf(max(0.f,sinf(u*2.48f)))*(.55f+.45f*u))+.09f*u*u;
 float Z=(.125f*sinf(u*3.5f)+.14f*f*f*u+.05f*sinf(f*4+i+u*2+t)*u+.02f*l)+lip*.6f;
 V3 p={X*cosf(beta)-Z*sinf(beta),Y,X*sinf(beta)+Z*cosf(beta)+.05f*l};
 return project((p.rx(up).rz(angle+turn)*leng+origin).rx(tilt));};
 for(int j=0;j<=N;j++){
 float u=float(j)/N;
 P last;C lc;
 for(int k=0;k<=M;k++){
 float f=k*2.f/M-1;
 P p=point(u,f);
 float vig=.74f+.19f*cosf(f*5+u*4+i)+.09f*cosf(f*18+i+u*2)+.07f*r(k+key);
 C c=col*((.25f+.98f*u*u)*vig+(.24f+.1f*l)*sq(f)*u)+C{105,5,19}*(.36f+.38f*sinf(u*4))+
 C{28,3,15}*(1-u);
 c+=gold*((.09f+.18f*warm)*u+(.45f+.34f*warm)*sq(s(.81f,1.f,u))*(.78f+.34f*cosf(f*8+i)));
 if(k==0||k==M)c+=gold*.48;
 if(j&&k){tri(ps[k-1],last,p,cs[k-1],lc,c,op);tri(ps[k-1],p,ps[k],cs[k-1],c,cs[k],op);}
 if(j&&(k==0||k==M||(!tiny&&k%3==0)))line(ps[k],p,gold,k%M==0?1.4f:.65f,op*(k%M==0?.68f:.25f*u),true);
 if(j==N&&k)line(last,p,lite,max(.76f,min(rad*.004f,2.6f)),op*.82,true);
 if(k){ps[k-1]=last;cs[k-1]=lc;}last=p;lc=c;
 }ps[M]=last;cs[M]=lc;}
 if(!tiny)for(int k=0;k<95;k++){
 float u=1-.83f*sq(R(key*143+k)),v=r(key*154+k);
 P x=point(u,v);glow(x,.54f+min(3.8f,rad*.005f)*R(17001+k),lite*(op*u*R(key+930+k)));
 }
 }}
 P center=project(V3{0,0,.16f}.rx(tilt));
 float a=opacity*(1-st(500,501))*s(1.4f,.2f,burst);
 for(int i=0;i<(tiny?36:180);i++){
 float an=i*2.4f+spin;float d=sqrtf(R(i+6338))*(.12f+.058f*open);
 V3 top=V3{d*(1+burst*8),0,.3f+R(i+3)*.17f+.035f*cosf(t*2+i)}.rz(an).rx(tilt);
 P pt=project(top);
 line(center,pt,gold,.9f,a*.64);dot(pt,min(rad*.008f,4.2f),lite*1.75,a);glow(pt,min(rad*.025f,12.f),gold*a*.6);
 }
 glow(center,rad*.36,gold*(.86f+hi*.36f)*a);
}
