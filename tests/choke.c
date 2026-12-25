#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#define KC_TEST
static int slot,pads[12],db[8][3];
static uint32_t voices[12][5];
#define KC_SLOT slot
#define KV_DRUM_SLOT slot
#define KC_OBJ(s) (100u+(s))
#define KC_V(i) voices[i]
#define KC_PAD(i) pads[i]
static int op1_setting_get(char *f,char *k,int d){return db[k[2]-48][k[3]-48];}
static void op1_setting_set_later(char *f,char *k,int d){db[k[2]-48][k[3]-48]=d;}
#include "plugins/keyvel/classic_choke.h"
static void voice(int i,int p,int blocks){
 pads[i]=p;voices[i][0]=0x0190FAC4;voices[i][1]=KC_OBJ(slot);voices[i][3]=2;voices[i][4]=blocks;
}
int main(void){
 kc_ready=1;
 for(slot=0;slot<8;slot++){
  voice(0,0,2);
  for(int p=0;p<24;p++)assert(kc_group(slot,p,(slot+p)%5)==(slot+p)%5);
 }
 memset((void*)kc_groups,0,sizeof kc_groups);kc_load();
 for(slot=0;slot<8;slot++){
  voice(0,0,2);
  for(int p=0;p<24;p++)assert(kc_group(slot,p,-1)==(slot+p)%5);
 }
 slot=3;
 for(int a=0;a<5;a++)for(int b=0;b<5;b++){
  voice(0,0,7);voice(1,1,1);voice(2,1,9);voice(3,0,12);voices[3][1]++;
  voice(4,0,9);voices[4][0]=0;voice(5,25,1);voice(6,0,1);voices[6][3]=0;
  kc_group(slot,0,a);kc_group(slot,1,b);
  kc_bus(0,64);
  assert(voices[0][3]==(a&&a==b?0:2));
  for(int i=1;i<=5;i++)assert(voices[i][3]==2);
 }
 voice(0,0,1);voice(1,1,1);kc_bus(0,64);assert(!voices[0][3]&&voices[1][3]);
 kc_ready=0;voice(0,0,9);kc_bus(0,64);assert(voices[0][3]==2);
 puts("PASS 192 assignments, 25 group pairs, same pad, slot isolation, non-sampler, simultaneous hits, disabled hook");
}
