/* HK beta 25 NFP490 Classic. Temporary first-page locks based on seq/plk.c and
   kennel/kn_midi.c (Hundekraft, xoza, tencur). GPL-3.0-or-later. */
extern volatile uint8_t kn_kbarea_shown;
#ifndef HOST_VEL
#define VSLOT (*(volatile int *)0xFF8016D4 & 7)
#define VMODE (*(volatile int *)0xFF907D58)
#define VT(s,g) (((volatile int *)((g)==2?0xFF801754:(g)?0xFF801734:0xFF8016E4))[s])
#define VW(s,g) ((volatile int16_t *)(((g)==2?0xFF8015C4:(g)?0xFF801444:0xFF8013C4)+16*(s)))
#define VR(t,g,k) ((const int16_t *)((g)?0x01DE5C50+(t)*48+(k)*6:0x01DE5890+(t)*64+(k)*8))
#define VFX(s,g) (((int (*)(int))((g)==2?0x0196725C:0x0196727C))(s))
#define VDSLOT (*(volatile int *)0x01AAAC10)
#endif
static struct {int live,s,g,k,t,owner,base,last;} lockv;
static uint32_t heldv;
static void restorev(void){
 if(!lockv.live)return;
 lockv.live=0;
 int s=lockv.s,g=lockv.g,k=lockv.k;
 volatile int16_t *w=VW(s,g);
 if(VT(s,g)==lockv.t&&w[4]==lockv.owner&&w[k]==lockv.last)w[k]=lockv.base;
}
static const char *whyv;
static int applyv(int dest,int value){
 restorev();
 int drum=KV_BANK==1;
 whyv="play keys";
 if(!heldv||VMODE!=drum||dest<(drum?5:1)||dest>8)return 0;
 int s=drum?(KV_DRUM_SLOT&7):VSLOT,g=drum?2:dest>4,k=(dest-1)&3,t=VT(s,g);
 whyv="slot changing";
 if(s!=(drum?VDSLOT:(op1_current_slot()&7)))return 0;
 whyv="enable fx";
 if(g&&!VFX(s,g))return 0;
 whyv="unknown engine";
 if(t<0||t>(g?15:31))return 0;
 volatile int16_t *w=VW(s,g);
 int lo=0,hi=32767;
 // Iter hosts HK synths (including Bloodmoon). Their first four words are Q15.
 if(g||t!=14||w[4]<=0x5300||w[4]>0x533f){
  const int16_t *r=VR(t,g,k);
  whyv="linked parameter";
  if(!g&&r[3]!=0&&r[3]!=1)return 0;
  lo=r[0];hi=r[1];
 }
 whyv="parameter range";
 if(hi<=lo||w[k]<lo||w[k]>hi)return 0;
 lockv.s=s;lockv.g=g;lockv.k=k;lockv.t=t;lockv.owner=w[4];
 lockv.base=w[k];lockv.last=lo+(hi-lo)*value/127;
 lockv.live=1;w[k]=lockv.last;return 1;
}
/* Leave the press and the queued long-press reload to kbarea. A second
   down before release is its synthetic reload, never a short tap. */
static int drum_pending;
static int inputv(const op1_input *in){
 int c=in->code;
 if(in->type==OP1_IN_KEY&&c==3){
  if(in->pressed)drum_pending=(in->shift&&!drum_pending&&!kn_kbarea_shown)?1:-1;
  else {
   if(drum_pending==1&&VMODE==1&&KV_BANK==1&&!kn_kbarea_shown){
    vp_push(-1);
    kn_kbarea_shown=1;
    op1_screen_redraw();
   }
   drum_pending=0;
  }
 }
 if(in->type==OP1_IN_KEY&&((c>=13&&c<=15)||(c>=22&&c<=32)||(c>=39&&c<=42)||(c>=48&&c<=53))){
  uint32_t bit=1u<<(c>=48?c-30:c>=39?c-25:c>=22?c-19:c-13);
  if(in->pressed)heldv|=bit;else heldv&=~bit;
  if(!heldv)restorev();
  return 0;
 }
 if(in->type==OP1_IN_KNOB||in->pressed)restorev();
 // Priority 15 precedes kbarea (20). Dismiss our page before the
 // original T key is processed, without injecting a second key event.
 if(in->type==OP1_IN_KEY&&in->pressed&&kn_kbarea_shown==1&&c>=6&&c<=9){
  kn_kbarea_shown=0;
  vp_push(-2);
  op1_screen_redraw();
 }
 return 0;
}
