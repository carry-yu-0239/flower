#include "world.h"
#include "actors.h"
#include "land.h"
#include "show.h"
int main(int argc,char**argv){
 setup();int start=atoi(argv[1]),stop=atoi(argv[2]),step=atoi(argv[3]);double total=0;
 for(int n=start;n<stop;n+=step){
 double a=clock();beginframe(n);render();finish();total+=(clock()-a)/CLOCKS_PER_SEC;
 if(argc>4){char buf[200];sprintf(buf,"out/%s%05d.ppm",argv[4],n);FILE*f=fopen(buf,"wb");fprintf(f,"P6\n%d %d\n255\n",W,H);fwrite(pixels,1,sizeof pixels,f);fclose(f);}
 else fwrite(pixels,1,sizeof pixels,stdout);
 }
 fprintf(stderr,"%g ms/frame\n",total*1000/ceil((stop-start)*1./step));}
