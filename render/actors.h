void mother(Mat m,float a=1,float vanish=0){
 float sc=m.sc;
 auto draw=[&](initializer_list<P> pts,C c,C edge=gold,float width=1.15,float alpha=1){
 auto v=m.curve(pts,20);if(c.x>=0)poly(v,c,a*alpha);if(width>0)path(v,edge,width*sc,a*alpha);};
 C none{-1,0,0},hair{5,8,16};
 // mantle and collar
 draw({{-90,72},{-107,152},{-78,190},{-182,224},{-368,292},{-366,393},{-513,635},{-222,764},{122,702},{220,690},{184,382},{177,317},{78,237},{25,198},{53,137},{89,105}},C{11,12,24},gold,2);
 for(int i=0;i<30;i++){
 float f=i/29.f;auto v=m.curve({{-89,160+76*f},{-143,216+76*f},{-263+122*f,230+f*125},{-323+186*f,510}});
 path(v,i%6==0?gold:C{80,111,119},i%6==0?1.1*sc:.72*sc,a*(.15+.29*R(44+i)));
 }
 draw({{-113,158},{-67,212},{47,262},{161,345},{136,276},{116,254},{67,228},{16,212},{-38,189},{-106,149}},C{79,9,23},gold,1.8);
 for(int i=0;i<4;i++)draw({{-102,155+i*3},{-54,197+i*6},{55,225+i*7},{143,316+i*6}},none,i==0?gold:red,.95,.7);
 // face
 vector<P>face=m.curve({{-134,-80},{-88,-199},{85,-207},{136,-98},{147,-74},{144,-48},{148,-31},{147,-23},{144,-15},{143,-9},{146,3},{160,21},{174,32},{185,42},{174,47},{161,49},{151,50},{154,60},{158,65},{161,70},{155,74},{147,76},{151,78},{159,79},{155,85},{150,93},{145,88},{144,99},{142,115},{145,136},{126,139},{106,144},{67,127},{53,130},{40,154},{44,205},{76,232},{-43,196},{-88,146},{-112,98},{-156,43},{-188,-17},{-134,-80}},12);
 fill(face,[&](float x,float y){P q=(P{x,y}-m.o).rot(-m.ang)*(1/sc);float l=sat((q.x*m.fx-15)/150);
 return C{12,11,22}+C{27,14,15}*l+C{76,31,13}*sq(l*l);},a);
 path(face,gold*1.35,1.55*sc,a);
 draw({{53,130},{22,117},{-20,87},{-32,60}},none,gold,.65,.62);
 // sculpted brow and lashes
 draw({{68,-31},{87,-48},{126,-38},{135,-26},{108,-32},{114,-44},{68,-31}},hair,gold,.45,.77);
 draw({{77,-6},{102,11},{119,12},{143,0},{124,22},{104,12},{77,-6}},ink,gold,.82);
 draw({{107,6},{124,12},{137,7},{151,-3}},none,lite,1.3);
 draw({{111,4},{125,8},{136,2},{140,-3}},none,gold,.7);
 draw({{123,74},{133,72},{145,64},{157,66},{151,75},{149,76},{123,74}},ruby,red,1);
 draw({{131,76},{144,80},{150,75},{155,80},{153,87},{137,85},{131,76}},red,red,.5);
 // tresses
 draw({{-44,104},{-99,106},{-166,88},{-192,-10},{-223,-92},{-171,-206},{-70,-219},{9,-234},{120,-202},{137,-125},{146,-99},{141,-91},{137,-86},{107,-123},{97,-115},{75,-78},{51,-27},{-2,-42},{-11,33},{-18,72},{-31,76},{-44,104}},hair,gold,1.7);
 for(int j=0;j<45;j++){
 float f=j/44.f;
 draw({{126-9*f,-110-42*f},{80,-149-f*99},{68-186*f,-2-210*f},{-135-35*f,24-94*f}},none,j%7?C{55,73,84}:gold,.38+R(33+j)*1.13,.08+.45*R(711+j));}
 draw({{-88,21},{-161,16},{-270,-32},{-231,-143},{-209,-210},{-122,-219},{-85,-129},{-63,-69},{-39,-10},{-88,21}},hair,gold,1.3);
 for(int j=0;j<26;j++){
 float f=j/26.f;draw({{-221+126*f,-161+19*f},{-256+142*f,-27},{-133,-8-53*f},{-64,-32-48*f}},none,j%6?C{50,65,83}:gold,.8,.41);}
 for(int j=0;j<6;j++){
 float u=j*2.2f;float k=17*sinf(t*1.27+j*.36);
 draw({{87-u,-124},{120-u,-76},{48+u,5},{51+u,36},{58+u,70},{73+k,102},{68+k+u,138+u}},none,j%2?ink:gold,j%2?2.1:.7,.6);
 }
 for(int i=0;i<16;i++){
 float q=i*1.8f,k=sin(t*1.22+q*.1)*33;
 draw({{-171+q,-76},{-206-q,63},{-118-q,108},{-185-q+k,207},{-263-q+k,315},{-303-q,221+k},{-397-q,365+k}},none,i%4?C{34,43,62}:gold,i%4?2:.6,.47);
 }
 draw({{-27,41},{-98,-33},{-24,-49},{-20,5}},C{35,19,23},gold,.94);
 draw({{-39,19},{-72,-15},{-30,-30},{-36,3}},none,gold,.7,.64);
 gem(m({-32,39}),sc*5,red,a);
 for(int j=0;j<7;j++){
 Mat l=m.sub({-32-j*16.f,39-j*7.f},1,-m.ang*m.fx+.094f*sinf(t*2.6f+j*.34f)+.045f*sinf(t+j));
 float len=j==0?79:73+41*R(363+j);
 line(l({0,0}),l({0,len}),gold,sc*.7,a);
 for(int k=1;k<7;k++)dot(l({0,k*len/7}),1.5*sc,lite,a);
 P g=l({0,len});gem(g,(j?3:5)*sc,j%2?red:ice,a);
 if(!j){auto v=l.curve({{0,len+5},{-16,len+23},{0,len+34},{0,len+35},{0,len+34},{16,len+23},{0,len+5}});poly(v,ruby,a);path(v,gold,sc,a);}
 }
 for(int j=0;j<4;j++){
 Mat b=m.sub({-133,-79},1,-.48+j*.4f);
 line(b({0,0}),b({-39,-177}),gold,2.2*sc,a);
 gem(b({-39,-177}),sc*5,red,a);
 for(int k=0;k<6;k++){
 P d=b({-23-k*2.f,-115-9.f*k});P e=d+P{(k%2?1:-1)*15.f,-10}.rot(b.ang)*sc;
 line(d,e,gold,.9*sc,a);dot(e,3.5*sc,lite,a);
 }}
 // drifting particles lifting from outline
 if(vanish>.002)for(int i=0;i<3200;i++){
 P p=face[int(R(i+700)*face.size())];float d=vanish*(.2f+R(i));p=p+P{r(i+324)*215-49,-R(i+275)*405}*d;
 glow(p,1+3*R(i+874),gold*(sin(pi*vanish)*R(i+12))); }
}
P pin(Mat m){return m({-143,-86});}
void boy(Mat m,float adult=0,float stride=0,float hand=0,float op=1){
 float sc=m.sc;C black{5,7,14};
 auto shape=[&](initializer_list<P> pts,C c,C linec=gold,float w=1.3f){auto v=m.curve(pts);poly(v,c,op);path(v,linec,sc*w,op*.75f);};
 for(int j:{-1,1}){
 Mat k=m.sub({j*8.f,66},1,j*(.11f+stride*.18f));
 auto leg=k.curve({{-9,0},{-10,18},{-5,49+adult*34},{-6,64+adult*34},{-6,69+adult*34},{10,69+adult*34},{12,66+adult*34},{13,63+adult*34},{7,59+adult*34},{6,58+adult*34},{8,42},{11,18},{8,0}});
 poly(leg,black,op);path(leg,gold,.85f*sc,.76*op);}
 shape({{-8,13},{-11,22},{-25,17},{-28-6*adult,34},{-29-6*adult,60},{-36-6*adult,66},{-28,71},{-19,73},{-23,57},{-16,49},{-15,64},{-22,79},{-26,89},{-11,93},{13,98},{27,88},{22,70},{19,48},{21,41},{27,54},{19,66},{27,72},{37,75},{36+adult*5,52},{28+adult*6,31},{24,15},{12,23},{8,10}},black);
 shape({{-11,15},{-20,6},{-21,-17},{-12,-20},{-6,-26},{12,-24},{15,-18},{25,-14},{17,8},{10,15},{5,20},{-6,19},{-11,15}},black);
 for(int i=0;i<46;i++){float f=i/45.f;P p=polar(3.06f+f*3.30f,18)+P{0,-4};P h=p+P{-6.f+1.9f*sinf(t*4+i),r(i+77)*5};
 line(m(p*.75),m(h),black,sc*1.9,op);if(i%4==0)line(m(p),m(h),gold,.44*sc,.79*op);}
 if(false){
 Mat k=m.sub({21,31},1,-hand*2.22);
 auto v=k.curve({{-6,0},{-11,28},{-7,36},{-6,54},{-5,64},{6,61},{6,55},{5,26},{8,8},{5,0}});
 poly(v,black,op);path(v,gold,sc*.96,op);}
 scarf(m({-1,21}),7.4*sc,sc*(172+19*sinf(t*2)),.18f,op,1);
 shape({{-18,14},{-9,16},{11,16},{17,12},{17,17},{19,23},{16,24},{8,26},{-18,25},{-18,23}},ruby,red);
}
void crane(Mat m,float flap,float rear=0,float flame=0,bool ribbon=true,float alpha=1){
 float sc=m.sc;C feather=mix(C{244,242,213},C{255,199,95},flame),shadow=mix(C{88,133,148},C{182,21,18},flame);
 auto wing=[&](int side){
 float h=float(side);
 float theta=flap+side*.075f;
 auto wp=[&](float u,float v){
 float root=.2f+1.01f*sinf(theta),bend=.18f+.99f*sinf(theta-1.13f);
 float a=min(u,.46f),b=max(u-.46f,0.f);
 float lateral=(a*cosf(root)+b*cosf(bend))*293,ver=(a*sinf(root)+b*sinf(bend))*293;
 float x=19+u*53-u*u*112-v*(55+46*sinf(pi*u));
 float vx=x*(1-rear)+h*lateral*(.40f+.60f*rear);
 float vy=-ver+h*(1-rear)*lateral*.24f+x*rear*(-.83f)+v*11;
 return m({vx,vy});
 };
 for(int i=26;i>=0;i--){
 float f=i/26.f;float u=.11f+.8f*f;
 P a=wp(.87f*u,0),b=wp(u+.09f+s(.57,1,f)*.055f,.94f-.34f*powf(f,4));
 P off=(b-a).unit().perp()*(sc*(10+10*f));
 P midp=mix(a,b,.56f)+off*(.32f*sinf(f*5+theta));
 auto v=vector<P>{a,mix(a,midp,.46f)-off*.57f,midp-off,mix(midp,b,.6f)-off*.62f,b,mix(midp,b,.62f)+off*.4f,midp+off,mix(a,midp,.5f)+off*.64f};
 C edge=mix(feather,flame>.4?ruby:C{13,24,39},s(.45,.7,f));
 C c=mix(edge,shadow,.12f+.15f*sinf(f*17+t*4)+.21f*(side<0));
 poly(v,c,alpha);line(midp,b,mix(gold,ivory,flame),max(.54f,sc*.69f),alpha*.78);
 if(sc>.42)path(v,gold,max(.46f,sc*.62f),alpha*.61);
 }
 for(int i=0;i<30;i++){
 float u=i/30.f,w=(i+1)/30.f;
 auto color=[&](float q){return mix(feather,shadow,(.16f+.17f*cosf(q*9+theta)+.25f*(side<0)));};
 P a=wp(u,0),b=wp(w,0),d=wp(u,.49f-.43f*sq(u)),e=wp(w,.49f-.43f*sq(w));
 tri(a,b,e,feather,feather,color(w),alpha);tri(a,d,e,feather,color(u),color(w),alpha);line(a,b,lite*1.65,sc*1.7,alpha);
 if(i%2==0)line(a,d,ivory,.58*sc,alpha*.74);
 }
 };
 if(ribbon){
 scarf(m({25*(1-rear),0}),sc*10,sc*(468+34*sinf(t)),rear*(-1.52f)-.12f,alpha,3);
 scarf(m({25*(1-rear),0}),sc*4,sc*593,rear*(-1.64f)+.08f,alpha,1);}
 wing(-1);
 Mat k=m.sub({0,0},1,-rear*1.57f);
 for(float f:{-1.f,1.f}){
 line(k({-26,6}),k({-144.f,f*4+6}),ink,2.4*sc,alpha);line(k({-98,5+f*2}),k({-155,f*6+5}),gold,sc*.88,alpha);}
 auto v=k.curve({{-82,5},{-62,-5},{-30,-22},{-5,-19},{29,-14},{30,-5},{60,-8},{82,-12},{96,-18},{116,-15},{114,-12},{116,-7},{116,-5},{90,-9},{61,6},{41,6},{18,14},{1,26},{-37,14},{-60,9},{-66,9},{-82,5}});
 poly(v,feather,alpha);path(v,gold,sc,alpha);
 auto neck=k.curve({{34,-6},{90,-9},{93,-26},{119,-15},{124,-8},{119,-3},{116,-4},{88,-9},{74,7},{40,6}});
 poly(neck,ink,alpha);
 dot(k({111,-16}),sc*7,red*1.3,alpha,sc*4);dot(k({116,-10}),sc*1.6,ivory,alpha);
 poly({k({119,-12}),k({166,-13}),k({118,-6})},gold,alpha);line(k({119,-11}),k({161,-13}),lite,sc,alpha);
 wing(1);
 if(ribbon){gem(k({29,2}),sc*6,red,alpha);glow(k({28,2}),sc*29,red*alpha*.6);}
}
