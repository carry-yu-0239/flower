#include<bits/stdc++.h>
using namespace std;
#ifndef RES
#define RES 1600
#endif
constexpr int W=RES,H=W*9/16; constexpr float S=W/1600.f,pi=M_PI,tau=pi*2,dt=60.f/124;
inline float sat(float x){return min(1.f,max(0.f,x));}
inline float sq(float x){return x*x;}
inline float fract(float x){return x-floorf(x);}
inline float sm(float x){x=sat(x);return x*x*(3-2*x);}
inline float s(float a,float b,float x){return sm((x-a)/(b-a));}
inline float bell(float x){return expf(-x*x);}
template<class A> inline A mix(A a,A b,float f){return a+(b-a)*f;}
unsigned hash32(unsigned i){i=(i^61)^(i>>16); i*=9;i^=i>>4;i*=0x27d4eb2d;i^=i>>15;return i;}
inline float R(int i){return (hash32(i)&0xffffff)/16777216.f;}
inline float r(int i){return R(i)*2-1;}
float noise(float u,int seed){int i=floorf(u);return mix(r(i+seed),r(i+1+seed),sm(u-i));}
struct P{float x,y; P operator+(P b)const{return{x+b.x,y+b.y};} P operator-(P b)const{return{x-b.x,y-b.y};} P operator*(float f)const{return{x*f,y*f};} P perp()const{return{-y,x};} float len()const{return sqrtf(x*x+y*y);} P unit()const{return *this*(1.f/max(.001f,len()));} P rot(float a)const{return{x*cosf(a)-y*sinf(a),x*sinf(a)+y*cosf(a)};}};
inline P polar(float a,float b=1){return {cosf(a)*b,sinf(a)*b};}
struct alignas(16) C{
 float x=0,y=0,z=0,d=0;
 C operator+(C b)const{return{x+b.x,y+b.y,z+b.z};}
 C operator-(C b)const{return{x-b.x,y-b.y,z-b.z};}
 C operator*(float f)const{return{x*f,y*f,z*f};}
 C operator*(C b)const{return{x*b.x,y*b.y,z*b.z};}
 C &operator+=(C b){return *this=*this+b;}
};
constexpr C gold{255,169,72},lite{255,224,164},red{248,32,29},ice{108,219,217},ink{4,6,15},ivory{255,245,212},ruby{142,6,20};
struct Tex{float a,b;};Tex tex[2048][2048];
inline Tex T(float x,float y){return tex[int(y+32768)&2047][int(x+32768)&2047];}
struct Amp{float lo,mid,hi,hit;}env[32000];
float t,beat,kick,snap,lo,hi,mid,on,fade,shake,aberr,blm;
int frame;
float at(int n){return 12.621f+dt*n;}
float st(float a,float b){return s(a,b,t);}
float win(float a,float b,float f){return st(a,a+f)*st(b,b-f);}
float pulse(float d,float ofs=0,float k=5){return expf(-fract((beat-ofs)/d)*d*k);}
C pic[H][W];
inline void paint(C& p,C c,float a){p=p+(c-p)*a;}
void glow(P p,float w,C c,float v=0){
 p=p*S;w*=S;v=v?v*S:w;if(w<.2f||v<.2f)return;
 float iw=1/(w*w),ih=1/(v*v);
 for(int y=max(0,int(p.y-v));y<min(H,int(p.y+v+1));y++){
 float u=1-sq(y-p.y)*ih;if(u<0)continue;float h=w*sqrtf(u);
 for(int x=max(0,int(p.x-h+1));x<min(W,int(p.x+h+1));x++){float f=u-sq(x-p.x)*iw;pic[y][x]+=c*(f*f*f);}
 }}
void dot(P p,float w,C c,float a=1,float v=0){
 p=p*S;w*=S;v=v?v*S:w;if(w<=0||v<=0||a<.002)return;
 float iw=1/w,ih=1/v;
 for(int y=max(0,int(p.y-v));y<min(H,int(p.y+v+2));y++){
 float u=sat(v+.5f-fabsf(y-p.y));float h=w*sqrtf(sat(1-sq((y-p.y)*ih)))+.5f;
 for(int x=max(0,int(p.x-h));x<min(W,int(p.x+h+1));x++)paint(pic[y][x],c,sat(h-fabsf(x-p.x))*a*u);
 }}
void line(P a,P b,C c,float w=1,float al=1,bool add=false){
 if(w<=0||al<.001)return;
 a=a*S;b=b*S;w*=S;
 if(max(a.x,b.x)<-w||min(a.x,b.x)>W+w||max(a.y,b.y)<-w||min(a.y,b.y)>H+w)return;
 bool fl=fabsf(b.x-a.x)<fabsf(b.y-a.y);
 if(fl){swap(a.x,a.y);swap(b.x,b.y);}
 if(a.x>b.x)swap(a,b);
 int l=fl?H:W,h=fl?W:H;float k=(b.y-a.y)/max(.00001f,b.x-a.x);
 float wd=w*sqrtf(1+k*k),pad=min(w*.27f,.75f),d=wd*.5f+.5f;
 for(int x=max(0,int(a.x+.5f-pad));x<min(l,int(b.x+pad+.5f));x++){
 float z=a.y+(x-a.x)*k;
 for(int y=max(0,int(z-d+1));y<min(h,int(z+d+1));y++){
 float f=max(0.f,min(min(1.f,wd),d-fabsf(y-z)))*al;
 C&q=fl?pic[x][y]:pic[y][x]; if(add)q+=c*f;else paint(q,c,f);
 }}}
void path(const vector<P>&v,C c,float w=1,float a=1,bool add=false){for(int i=1;i<(int)v.size();i++)line(v[i-1],v[i],c,w,a,add);}
template<class F> void fill(const vector<P>&v,F color,float a){
 if(!v.size()||a<=.001)return;
 struct Edge{int y,stop;float x,d;};vector<Edge> edges;edges.reserve(v.size());P p=v.back()*S;
 for(P q:v){q=q*S;P u=p,b=q;p=q;if(u.y>b.y)swap(u,b);int y=max(0,int(ceilf(u.y))),z=min(H,int(ceilf(b.y)));if(y>=z)continue;
 float d=(b.x-u.x)/(b.y-u.y);edges.push_back({y,z,u.x+(y-u.y)*d,d});}
 if(edges.empty())return;
 sort(edges.begin(),edges.end(),[](Edge l,Edge h){return l.y<h.y;});
 vector<Edge>ac;ac.reserve(12);int j=0;
 for(int y=edges[0].y;j<(int)edges.size()||ac.size();y++){
 while(j<(int)edges.size()&&edges[j].y<=y)ac.push_back(edges[j++]);
 sort(ac.begin(),ac.end(),[](Edge l,Edge h){return l.x<h.x;});
 for(int k=0;k+1<(int)ac.size();k+=2){float x0=ac[k].x,x1=ac[k+1].x;
 int i=max(0,int(x0+.5f)),n=min(W,int(x1+.5f));if(i>=n)continue;
 for(int x=i;x<n;x++){C c=color(x/S,y/S);paint(pic[y][x],c,a);}
 }
 for(int k=ac.size()-1;k>=0;k--){ac[k].x+=ac[k].d;if(y+1>=ac[k].stop){ac[k]=ac.back();ac.pop_back();}}
 }}
inline void poly(const vector<P>&v,C c,float a=1){fill(v,[&](float,float){return c;},a);}
void tri(P a,P b,P c,C ca,C cb,C cc,float alpha=1){
 a=a*S;b=b*S;c=c*S;
 if(a.y>b.y){swap(a,b);swap(ca,cb);}if(b.y>c.y){swap(b,c);swap(cb,cc);}if(a.y>b.y){swap(a,b);swap(ca,cb);}
 int y0=max(0,int(ceilf(a.y))),y1=min(H,int(ceilf(c.y)));if(y0>=y1)return;
 float i=1/(c.y-a.y),k=(c.x-a.x)*i;C dc=(cc-ca)*i;
 float delta=b.x-a.x-k*(b.y-a.y); if(fabsf(delta)<.00001)return;
 C dx=(cb-ca-dc*(b.y-a.y))*(1/delta);
 for(int y=y0;y<y1;y++){
 float p=a.x+(y-a.y)*k,q=y<b.y?a.x+(y-a.y)*(b.x-a.x)/(b.y-a.y):b.x+(y-b.y)*(c.x-b.x)/(c.y-b.y);
 int j=max(0,int(ceilf(min(p,q)))),m=min(W,int(ceilf(max(p,q))));
 C v=ca+dc*(y-a.y)+dx*(j-p);
 for(int x=j;x<m;x++,v+=dx)paint(pic[y][x],v,alpha);
 }}
void ring(P p,float ra,C c,float w=1,float a=1,float start=0,float end=tau,float aspect=1){
 int n=clamp(int(sqrtf(fabsf(ra))*(end-start)*.85f),8,560);P prev;
 for(int i=0;i<=n;i++){P x=polar(mix(start,end,float(i)/n),ra);x.y*=aspect;x=x+p;if(i)line(prev,x,c,w,a);prev=x;}}
struct Mat{
 P o;float sc=1,ang=0,fx=1;
 P operator()(P p)const{return o+P{p.x*fx,p.y}.rot(ang)*sc;}
 Mat sub(P p,float s=1,float a=0,float f=1)const{return {(*this)(p),sc*s,ang+a*fx,fx*f};}
 vector<P> curve(initializer_list<P> pts,int n=14)const{
 vector<P>v;auto b=pts.begin();P a=(*this)(*b++);v.push_back(a);
 while(b+2<pts.end()){P l=(*this)(*b++),h=(*this)(*b++),d=(*this)(*b++);
 for(int i=1;i<=n;i++){float f=float(i)/n,g=1-f;v.push_back(a*(g*g*g)+l*(3*g*g*f)+h*(3*g*f*f)+d*(f*f*f));}a=d;}return v;}
};
void gem(P p,float rad,C col,float op=1){
 dot(p,rad*1.18,gold,op);dot(p,rad,ink,op);dot(p,rad*.84,col*.62,op);dot(p+P{0,rad*.28f},rad*.54,col,op);dot(p-P{rad*.28f,rad*.33f},rad*.22,ivory,op);glow(p,rad*2,col*.24*op);}
void star(P p,float rad,C c,float f=1){
 glow(p,rad*3,c*.45*f);glow(p,rad*4,c*f,max(1.1f,rad*.095f));glow(p,rad*.14,c*.7*f,rad*1.65);glow(p,rad*.54,c*1.6*f);}
constexpr int D=4,BW=W/D,BH=H/D;
C bf[BH][BW],tmp[BH][BW],sf[BH][BW];
void blur(int r){
 float k=1.f/(r*2+1);
 for(int y=0;y<BH;y++){
 C c=bf[y][0]*(r+1);for(int i=1;i<=r;i++)c+=bf[y][i];
 for(int x=0;x<BW;x++){tmp[y][x]=c*k;c+=bf[y][min(BW-1,x+r+1)]-bf[y][max(0,x-r)];}}
 for(int x=0;x<BW;x++){
 C c=tmp[0][x]*(r+1);for(int i=1;i<=r;i++)c+=tmp[i][x];
 for(int y=0;y<BH;y++){bf[y][x]=c*k;c+=tmp[min(BH-1,y+r+1)][x]-tmp[max(0,y-r)][x];}}
}
unsigned char pixels[H][W][3],lut[8192];
void finish(){
 for(int y=0;y<BH;y++)for(int x=0;x<BW;x++){
 C c;for(int j=y*D;j<y*D+D;j++)for(int i=x*D;i<x*D+D;i++)c+=pic[j][i];c=c*(1.f/16);
 bf[y][x]=c*sat((c.x*.4f+c.y*.52f+c.z*.23f-90)*.009f);}
 blur(roundf(1.8*S));blur(roundf(2.4*S));memcpy(sf,bf,sizeof bf);
 blur(roundf(10*S));blur(roundf(12*S));
 for(int y=0;y<BH;y++)for(int x=0;x<BW;x++)bf[y][x]=(sf[y][x]*.31+bf[y][x]*.54)*blm;
 unsigned seed=hash32(frame);
 for(int y=0;y<H;y++){
 int i=y>>2,j=min(i+1,BH-1);
 float b=(y%4)*.25f,yy=sq(y*2.f/H-1);
 C row[BW+1];for(int x=0;x<BW;x++)row[x]=mix(bf[i][x],bf[j][x],b);row[BW]=row[BW-1];
 int sh=roundf(S*shake*(r((y/11)+seed)*.36+noise(y*.03,seed)*.45+(R(y/38+seed)<.15f?r(y/38+seed+12)*2:0)));
 int ca=int(aberr*S*(1+yy*.7)+abs(sh)*.32);
 for(int x=0;x<W;x++){
 int k=x>>2;C p=mix(row[k],row[k+1],(x%4)*.25f);
 int u=clamp(x+sh,0,W-1);C q=pic[y][u];if(ca){q.x=pic[y][min(W-1,u+ca)].x;q.z=pic[y][max(0,u-ca)].z;}
 float vin=1-.215f*(sq(x*2.f/W-1)+yy);
 seed=seed*1664525+1013904223;float n=((int)(seed>>24)-128)*.045f;C c=(p+q)*vin+C{n,n,n};
 auto f=[&](float x){return lut[clamp(int(x*fade*4),0,8191)];};
 auto v=pixels[y][x];v[0]=f(c.x);v[1]=f(c.y);v[2]=f(c.z);
 }}
}
void setup(){
 fread(tex,1,sizeof tex,fopen("tex","rb"));fread(env,1,sizeof env,fopen("amp","rb"));
 for(int i=0;i<8192;i++){float a=i*.25;lut[i]=roundf(a<=177?a:255-78*expf((177-a)/78));}
}
void beginframe(int n){
 frame=n;t=n/24.f;beat=(t-at(0))/dt;Amp a=env[int(t*100+.5f)];lo=a.lo;hi=a.hi;mid=a.mid;on=a.hit;
 kick=pulse(2,0,3.8)*(.38+.62*lo);snap=pulse(1,0,7)*(.3+.7*hi);
 fade=st(.08,1.7)*st(312.9,308.5);shake=aberr=0;blm=1;
}
