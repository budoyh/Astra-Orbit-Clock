/* Native desktop test. Compile with gcc -std=c11 -O2 verify.c -o verify */
#define HOST
#include "clock.c"
#include <stdio.h>
#include <assert.h>
static int count(Frame f) {
 int n=__builtin_popcount(f.h);
 for (int i=0;i<15;i++) n+=__builtin_popcount(f.chain[i]);
 return n;
}
int main(void){
 Time v;
 for(int h=0;h<24;h++){
  u8 raw[]={0x59,0x36,0x40|(h>=12?32:0)|bcd(h%12?h%12:12)};
  assert(decode(&v,raw)&&v.h==h&&v.m==36&&v.s==59);
 }
 assert(!decode(&v,(u8[]){0x60,0,0})&&!decode(&v,(u8[]){0,0x4a,0})&&!decode(&v,(u8[]){0,0,0x24}));
 for(unsigned sec=0;sec<86400;sec++){
  Time t={sec/3600,sec/60%60,sec%60};
  assert(decode(&v,(u8[]){bcd(t.s),bcd(t.m),bcd(t.h)})&&v.h==t.h&&v.m==t.m&&v.s==t.s);
  for(int mode=0;mode<4;mode++)
   assert(count(render(t,mode,sec*1000,false,false))==((int[]){3,8,12,144})[mode]);
 }
 assert(count(render(v,0,800,true,false))==0);
 assert(count(render(v,0,225,false,true))==4);
 for(int r=0;r<3;r++)for(int i=0;i<(r?60:24);i++){
  Frame f={0};pixel(&f,r,i);assert(count(f)==1);
  if(!r)printf("%d %d 1 %d\n",r,i,hours[__builtin_ctz(f.h)]);
  else for(int b=0;b<15;b++)if(f.chain[b])printf("%d %d %d %d\n",r,i,b+2,__builtin_ctz(f.chain[b]));
 }
 fprintf(stderr,"Passed 86400 times x 4 modes and RTC decoding. Output columns: ring index chip bit.\n");
 return 0;
}
