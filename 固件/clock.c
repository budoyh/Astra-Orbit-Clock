/* ASTRA CORE MK III - STM32F103C8T6, HSI 8 MHz. No vendor HAL required. */
#include <stdint.h>
#include <stdbool.h>
typedef uint8_t u8;
typedef uint32_t u32;
typedef struct {u8 h,m,s;} Time;
typedef struct {u32 h;u8 chain[15];} Frame;
static u8 bcd(u8 n){return (n/10)*16+n%10;}
static int decimal(u8 b){return ((b&15)>9)?255:(b>>4)*10+(b&15);}
static bool decode(Time *t, const u8 *raw){
 int s=decimal(raw[0]),m=decimal(raw[1]),h;
 if(raw[2]&0x40){
  h=decimal(raw[2]&31);
  if(h<1||h>12)return false;
  h=h%12+((raw[2]&32)?12:0);
 }else h=decimal(raw[2]);
 if(h>23||m>59||s>59)return false;
 *t=(Time){h,m,s};return true;
}
/* Each bank begins at 171 + 24*b degrees. Index zero sits at 87 degrees
   on both 60-LED rings, immediately clockwise from the 12 o'clock mark. */
static void pixel(Frame *f,int ring,int pos){
 if(ring==0)f->h|=1u<<((16+24-pos%24)%24);
 else{
  int u=(pos+14)%60;
  int bank=(15-u/4)%15,slot=u%4;
  f->chain[bank]|=1u<<(ring==1?3-slot:4+slot);
 }
}
static Frame render(Time t,int mode,u32 ms,bool setup,bool fault){
 Frame f={0};
 if(fault){
  if((ms/220)&1)for(int p=0;p<24;p+=6)pixel(&f,0,p);
  return f;
 }
 if(setup&&ms%1000>=600)return f;
 if(mode==3){
  f.h=0xffffff;
  for(int i=0;i<15;i++)f.chain[i]=0xff;
 }else if(mode==2){
  for(int i=0;i<4;i++){
   pixel(&f,0,ms/150+6*i);
   pixel(&f,1,ms/65+15*i);
   pixel(&f,2,59-(ms/40)%60+15*i);
  }
 }else{
  pixel(&f,0,t.h);pixel(&f,1,t.m);pixel(&f,2,t.s);
  if(mode==1){
   for(int i=1;i<5;i++)pixel(&f,2,t.s+60-i);
   pixel(&f,1,t.m+59);
  }
 }
 return f;
}
static const u8 hours[]={0,1,2,3,4,5,6,7,16,26,27,28,29,30,31,8,11,12,19,20,21,22,24,25};
#ifndef HOST
#define REG(a) (*(volatile u32 *)(uintptr_t)(a))
#define A 0x40010800u
#define B 0x40010c00u
#define C 0x40011000u
#define SCK 1
#define RCK 15
#define SER 7
#define OE_GATE 2
#define SCL 9
#define SDA 10
static void set(u32 p,unsigned n,bool hi){REG(p+16)=1u<<(n+(hi?0:16));}
static bool get(u32 p,unsigned n){return (REG(p+8)>>n)&1;}
static void pin(u32 p,unsigned n,u32 config){
 u32 a=p+4*(n/8),shift=(n%8)*4;
 REG(a)=(REG(a)&~(15u<<shift))|(config<<shift);
}
static void delaybit(void){for(volatile int j=0;j<10;j++)__asm volatile("nop");}
static void display(const Frame *f){
 for(int b=14;b>=0;b--)for(int j=7;j>=0;j--){
  set(B,SER,(f->chain[b]>>j)&1);__asm volatile("nop;nop;nop;nop");
  set(B,SCK,1);__asm volatile("nop;nop;nop;nop");set(B,SCK,0);
 }
 set(A,RCK,1);delaybit();set(A,RCK,0);
 for(unsigned i=0;i<24;i++)set(hours[i]<16?A:B,hours[i]&15,(f->h>>i)&1);
 set(B,OE_GATE,1);
}
static void io_init(void){
 REG(0x40021018)|=0x1d; // AFIO + GPIOA/B/C
 (void)REG(0x40021018);
 REG(0x40010004)=2u<<24; // SWD enabled, free JTAG GPIO pins
 set(B,OE_GATE,0);pin(B,OE_GATE,2);
 set(A,RCK,0);pin(A,RCK,2);
 set(B,SCK,0);pin(B,SCK,2);
 set(B,SER,0);pin(B,SER,2);
 for(unsigned i=0;i<24;i++)pin(hours[i]<16?A:B,hours[i]&15,2);
 for(unsigned i=13;i<=15;i++)pin(C,i,4);
 set(A,SCL,1);set(A,SDA,1);pin(A,SCL,6);pin(A,SDA,6);
 Frame off={0};display(&off);
 REG(0xe000e014)=7999;REG(0xe000e018)=0;REG(0xe000e010)=5;
}
static void data(bool v){set(A,SDA,v);delaybit();}
static void clk(bool v){set(A,SCL,v);delaybit();}
static void start(void){data(1);clk(1);data(0);clk(0);}
static void stop(void){data(0);clk(1);data(1);}
static bool send(u8 v){
 for(int i=7;i>=0;--i){data((v>>i)&1);clk(1);clk(0);}
 data(1);clk(1);bool ack=get(A,SCL)&&!get(A,SDA);clk(0);return ack;
}
static u8 receive(bool last){
 u8 v=0;data(1);
 for(int i=0;i<8;++i){clk(1);v=(v<<1)|get(A,SDA);clk(0);}
 data(last);clk(1);clk(0);data(1);return v;
}
static bool transfer(u8 reg,u8 *buf,int len,bool read){
 if(!get(A,SDA)){
  data(1);for(int i=0;i<9;i++){clk(0);clk(1);}stop();
 }
 if(!get(A,SCL)||!get(A,SDA))return false;
 start();bool ok=send(0xd0)&&send(reg);
 if(ok&&read){start();ok=send(0xd1);}
 for(int i=0;ok&&i<len;i++){
  if(read)buf[i]=receive(i+1==len);else ok=send(buf[i]);
 }
 stop();return ok&&get(A,SDA)&&get(A,SCL);
}
static bool rtc_read(Time *t,bool *setup){
 u8 raw[3],flags;
 if(!transfer(15,&flags,1,true)||!transfer(0,raw,3,true))return false;
 *setup=(flags&128)!=0||!decode(t,raw);
 if(*setup)*t=(Time){0,0,0};
 return true;
}
static bool rtc_write(Time t){
 u8 raw[]={bcd(t.s),bcd(t.m),bcd(t.h)};
 u8 flags=0; // OSF=0, EN32kHz=0
 return transfer(0,raw,3,false)&&transfer(15,&flags,1,false);
}
static int key(int k){
 static unsigned ticks[3];
 unsigned v=ticks[k];
 if(get(C,13+k)){ticks[k]=0;return 0;}
 if(v<10000000)ticks[k]++;
 if(v==3)return 1;
 if(k==0)return v==300?2:0;
 return v>55&&v%14==0;
}
static void app(void){
 io_init();
 for(unsigned n=0;n<400;n++)delaybit();
 Time t={0};u32 ms=0,until=0;int mode=0;
 bool setup=false,fault=true;
 for(;;){
  if(!(REG(0xe000e010)&(1u<<16)))continue;
  if(ms%100==0){
   if(fault){u8 control=4;transfer(14,&control,1,false);}
   fault=!rtc_read(&t,&setup);
  }
  if(ms%10==0){
   int m=key(0),h=key(1),p=key(2);
   if(!fault){
    if(m==2){mode=3;until=ms+5000;}
    else if(m==1){
     if(setup)fault=!rtc_write(t);
     else mode=(mode+1)%3;
    }
    if(h||p){
     mode=0;t.s=0;
     if(h)t.h=(t.h+1)%24;
     if(p)t.m=(t.m+1)%60;
     fault=!rtc_write(t);setup=false;
    }
    if(mode==3&&(int32_t)(ms-until)>=0)mode=0;
   }
   Frame f=render(t,mode,ms,setup&&mode==0,fault);display(&f);
  }
  ms++;
 }
}
extern u32 _sidata,_sdata,_edata,_sbss,_ebss,_stack;
static void trap(void){set(B,OE_GATE,0);for(;;){}}
void reset_handler(void){
 u32 *src=&_sidata;
 for(u32 *d=&_sdata;d<&_edata;) *d++=*src++;
 for(u32 *d=&_sbss;d<&_ebss;) *d++=0;
 app();
}
__attribute__((used,section(".vectors")))
void (*const vectors[16])(void)={(void(*)(void))&_stack,reset_handler,[2 ... 15]=trap};
#endif
