/* NFP490 Classic, R246 DrumSampler only. GPL-3.0-or-later.
   Observe actual rendered hits, including sequenced ones. No patch writes.
   See kn_drum_declick.h (gate fade), sampedit.c and dp_voice.c (layout). */
#ifndef KC_TEST
#include "../../op1_bus.h"
#define KC_SLOT (*(volatile int *)0x01AAAC10)
#define KC_OBJ(s) (((volatile uint32_t *)0x01CC10CC)[s])
#define KC_V(i) ((volatile uint32_t *)(0xFFB00000u+20u*(i)))
#define KC_PAD(i) (((volatile int32_t *)0xFF801334)[i])
#endif
static volatile uint8_t kc_groups[8][24];
static int kc_ready;
static void kc_key(char *k,int s,int row){k[2]+=s;k[3]+=row;}
static void kc_load(void){
 for(int s=0;s<8;s++)for(int row=0;row<3;row++){
  char k[]="cg00";kc_key(k,s,row);
  uint32_t word=op1_setting_get("keyvel",k,0);
  for(int i=0;i<8;i++){
   unsigned g=(word>>(i*3))&7;
   kc_groups[s][8*row+i]=g<=4?g:0;
  }
 }
}
static int kc_group(int s,int p,int value){
 if(!kc_ready||(unsigned)s>=8||(unsigned)p>=24||s!=KC_SLOT||
    KC_V(0)[0]!=0x0190FAC4u||!KC_OBJ(s))return -1;
 if(value>=0&&value<=4&&kc_groups[s][p]!=value){
  kc_groups[s][p]=value;
  int row=p/8,word=0;
  char k[]="cg00";kc_key(k,s,row);
  for(int i=0;i<8;i++)word|=kc_groups[s][8*row+i]<<(i*3);
  op1_setting_set_later("keyvel",k,word);
 }
 return kc_groups[s][p];
}
static void kc_bus(int16_t *buf,int n){
 (void)buf;(void)n;
 int s=KC_SLOT;
 if(!kc_ready||(unsigned)s>=8||s!=(KV_DRUM_SLOT&7))return;
 uint32_t obj=KC_OBJ(s);
 if(!obj)return;
 int trigger[5]={-1,-1,-1,-1,-1};
 unsigned mask=0;
 for(int i=0;i<12;i++){
  volatile uint32_t *v=KC_V(i);
  if(v[0]!=0x0190FAC4u||v[1]!=obj||v[4]!=1||!v[3])continue;
  unsigned p=KC_PAD(i);
  if(p>=24)continue;
  unsigned g=kc_groups[s][p];
  if(g){mask|=1u<<g;trigger[g]=p;}
 }
 if(!mask)return;
 for(int i=0;i<12;i++){
  volatile uint32_t *v=KC_V(i);
  if(v[0]!=0x0190FAC4u||v[1]!=obj||!v[4]||!v[3])continue;
  unsigned p=KC_PAD(i);
  if(p>=24)continue;
  unsigned g=kc_groups[s][p];
  /* State 0 requests the native final gate block. Never reset the
     position, velocity, pad parameters or audio mix. */
  if((mask&(1u<<g))&&trigger[g]!=(int)p)v[3]=0;
 }
}
