#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>

/* FUSEBLOOM - a midsummer night in three fireworks */
typedef uint8_t U;
typedef int16_t I;
typedef uint16_t W;

#define NIGHT RGB(3,3,9)
#define MILK RGB(31,30,24)
#define HONEY RGB(31,22,6)
#define MINT RGB(9,30,26)
#define ROSE RGB(31,7,13)
const W paper[]={
 NIGHT,RGB(7,6,16),RGB(9,9,21),RGB(16,16,25),
 NIGHT,RGB(21,5,13),RGB(31,13,12),MILK,
 NIGHT,RGB(4,15,19),MINT,MILK,
 NIGHT,RGB(29,7,12),HONEY,MILK,
 NIGHT,RGB(12,7,16),RGB(25,8,13),RGB(31,18,13),
 NIGHT,RGB(12,7,17),RGB(15,13,24),RGB(27,19,23),
 NIGHT,RGB(1,2,6),RGB(8,6,14),RGB(29,11,9),
 NIGHT,RGB(4,7,14),RGB(6,14,21),MINT
};
const W sparks[]={
 0,ROSE,HONEY,MILK, 0,RGB(5,14,23),MINT,MILK,
 0,RGB(17,4,12),RGB(31,9,12),HONEY, 0,RGB(2,5,11),RGB(31,7,10),MILK,
 0,RGB(7,10,17),RGB(8,20,24),MINT, 0,RGB(20,7,15),RGB(31,14,12),MILK,
 0,RGB(7,6,17),RGB(14,13,25),RGB(21,24,29), 0,ROSE,HONEY,MILK
};
const U glyph[][7]={
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,6,8,16,31},
 {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,30,1,1,17,14},
 {6,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,2,12},
 {0,4,4,0,4,4,0},{0,2,4,8,4,2,0},{0,0,31,0,31,0,0},{0,8,4,2,4,8,0},
 {0,1,2,4,8,16,0},{4,4,4,4,4,0,4},{0,0,4,14,4,0,0},
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{15,16,16,16,16,16,15},
 {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
 {15,16,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
 {7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,25,21,19,19,17},{14,17,17,17,17,17,14},
 {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
 {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31}
};
/* Two bits per pixel, most significant pixel first. */
const W ornaments[][8]={
 {0,0,0,0,0,0,0,0},
 {0,0x0800,0,0,0,0x0001,0,0},
 {0,0,0x0080,0x02e0,0x0080,0,0,0},
 {0x0080,0x0240,0x0240,0x0990,0x2664,0x9999,0x5555,0x5ff5},
 {0x5555,0x5d35,0x5d35,0x5555,0x9999,0x5555,0x5775,0x5555},
 {0,0,0,0,0,0xaaaa,0x5555,0x5775},
 {0,0x0100,0x0540,0x0550,0x1554,0x5555,0x5555,0x5555},
 {0,0,0,0xaaaa,0,0x0550,0,0},
 {0,0,0,0,0x0006,0x0055,0x0169,0x5555},
 {0x0002,0x0002,0x002a,0x01aa,0x06bb,0x6fff,0xffff,0xffff},
 {0,0,0,0x5555,0,0,0,0},
 {0,0x0100,0x0540,0x1550,0x0554,0x0150,0,0},
 /* left half of a paper lantern */
 {0x0001,0x0001,0x00aa,0x0055,0x01aa,0x06ba,0x06ba,0x1555},
 {0x1aea,0x06ba,0x06aa,0x0155,0x00aa,0x0001,0x0002,0x0003},
 {0x0003,0x0001,0x00bb,0x0055,0x01ab,0x06fb,0x06ff,0x1aff},
 {0x1aff,0x06ff,0x06ab,0x0155,0x00bb,0x0001,0x0002,0x0003},
 {0,0x0300,0x0bc0,0x2ff0,0x0bc0,0x0300,0,0},
 {0,0,0x0180,0x02c0,0x0bf0,0x3ffc,0x2ff8,0x0aa0},
 /* crescent and wisps of cloud */
 {0x003f,0x03fc,0x0ff0,0x0fc0,0x3fc0,0x3f80,0xff80,0xff80},
 {0xffc0,0xbfc0,0x3ff0,0x3ffc,0x0fff,0x0bff,0x02ff,0x002a},
 {0x0002,0x0003,0x000c,0x003c,0xfff0,0xfff0,0xffc0,0xaa00},
 {0,0,0x0001,0x0015,0x1555,0,0x0015,0},
 {0,0,0x1500,0x5500,0x5555,0,0x4000,0},
 {0x0080,0x0080,0x02a0,0x1554,0xaaaa,0x1554,0x1dd4,0x5555},
 {0x1554,0x1554,0x8002,0x6999,0x1aa4,0x0550,0x0dd0,0x0550},
 {0,0,0x0002,0x0009,0x0026,0x0099,0x0266,0x5555}
};
const W objects[][8]={
 {0x0560,0x1ff4,0x6ff9,0x6559,0x6ff9,0x1ff4,0x0bd0,0x0240},
 {0x00c0,0x0080,0x02e0,0x4bf0,0x0be4,0x2ff8,0x3ffc,0x1aa4},
 {0x0200,0x0080,0x48c0,0x03a0,0x0bf0,0x2ff4,0x3ffc,0x1aa4},
 {0,0x0300,0x0bc0,0x6ff4,0x0bc0,0x0300,0,0x4001},
 {0x0200,0x0300,0x0bc0,0xaff8,0x0bc0,0x0300,0x0200,0},
 {0,0,0,0x03c0,0x03c0,0,0,0},
 {0,0,0,0x0280,0x0280,0,0,0},
 {0,0,0,0x0080,0,0,0,0},
 {0,0x0080,0x03e0,0x0ff8,0x0ff8,0x03e0,0x0080,0},
 {0,0,0x0800,0x02a0,0x02f0,0x0030,0,0},
 {0,0,0x0020,0x02a0,0x0f80,0x0c00,0,0},
 {0,0x0300,0x0bc0,0xbff8,0x0bc0,0x0300,0,0},
 {0,0,0x0280,0x0be0,0x0be0,0x0280,0,0}
};
U buf[16];
void unpack(const W *rows){
 U x,y,l,h;
 W r;
 for(y=0;y!=8;y++){
  r=*rows++; l=h=0;
  for(x=0;x!=8;x++){
   l=(l>>1)|((r&1)<<7); h=(h>>1)|((r&2)<<6); r>>=2;
  }
  buf[y*2]=l; buf[y*2+1]=h;
 }
}
const char logo[]="FUSEBLOOM";
void tiles(void){
 U i,y,j,x,w,mask,tx,ty;
 W line,shade,shape;
 for(i=0;i<43;i++){
  for(y=0;y<7;y++){
   w=glyph[i][y]<<2;
   buf[y*2]=y<5?w:0;
   buf[y*2+1]=w;
  }
  buf[14]=buf[15]=0;
  set_bkg_data(i+48,1,buf);
 }
 for(i=0;i<sizeof(ornaments)/16;i++){
  unpack(ornaments[i]);set_bkg_data(i?95+i:0,1,buf);
 }
 for(i=0;i<sizeof(objects)/16;i++){
  unpack(objects[i]);set_sprite_data(i,1,buf);
 }
 for(i=0;i<9;i++){
  for(tx=0;tx<2;tx++){
   shape=0;
   for(ty=0;ty<3;ty++){
    for(y=0;y<8;y++){
     j=ty*8+y;
     shade=shape>>1;
     shape=0;
     if(j<21){
      mask=glyph[logo[i]-48][j/3];
      for(x=0;x<5;x++) if(mask&(16>>x))shape|=(W)0xe000>>(x*3);
     }
     line=shade|shape;
     if(j>9)line=shade&~shape;
     if(j==10 || j==20)line|=shape;
     buf[y*2]=tx?(U)line:line>>8;
     buf[y*2+1]=tx?(U)shape:shape>>8;
    }
    set_bkg_data(128+i*6+tx*3+ty,1,buf);
   }
  }
 }
}

void cell(U x,U y,U t,U p){
 set_bkg_tile_xy(x,y,t);set_bkg_attribute_xy(x,y,p);
}
void line(U x,U y,const char *s,U p){
 while(*s){
  U c=*s;
  if(c==' ')c=0;
  if(c=='/')c=62;
  if(c=='!')c=63;
  if(c=='+')c=64;
  if(c=='<')c=59;
  cell(x++,y,c,p);
  s++;
 }
}
void digits(U x,U y,W n,U p){
 U i;
 for(i=0;i<4;i++){cell(x+3-i,y,48+n%10,p);n/=10;}
}
void skyline(void){
 U i,j,h;
 fill_bkg_rect(0,0,20,18,0);
 VBK_REG=1;fill_bkg_rect(0,0,20,18,0); VBK_REG=0;
 for(i=0;i<20;i++){
  for(j=1;j<14;j++){
   if(((j*37+i*21+j*i)&3)==0)cell(i,j,96,0);
  }
  h=(i*7+i/3)%3;
  if(i==2 || i==17)h=3;
  cell(i,15-h,(i==2||i==17)?118:(i&1)?98:120,6);
  for(j=16-h;j<=16;j++)cell(i,j,99,6);
  if(i==2||i==17)cell(i,13,119,6);
 }
 cell(1,1,113,5);cell(1,2,114,5);cell(2,2,115,5);
 cell(0,3,116,0);cell(1,3,117,0);cell(2,3,102,0);
 cell(17,2,102,0);cell(18,2,116,0);cell(19,2,117,0);
 cell(0,10,116,0);cell(1,10,117,0);cell(18,11,116,0);cell(19,11,117,0);
 cell(14,2,97,0);cell(15,11,97,0);cell(9,8,97,0);
 cell(7,6,97,0);cell(17,5,97,0);cell(4,10,97,0);
}
void lantern(U x,U y,U state){
 U col=state==2?3:state?2:4;
 U t=state==2?109:107;
 cell(x-1,y-1,t,col);cell(x,y-1,t,col|32);
 cell(x-1,y,t+1,col);cell(x,y,t+1,col|32);
}
void chime(W f,U env){
 NR21_REG=0x80; NR22_REG=env; NR23_REG=f; NR24_REG=128|(f>>8);
}
void boom(U power){
 NR41_REG=0;NR42_REG=power;NR43_REG=0x44;NR44_REG=128;
}
U count;
void obj(U x,U y,U t,U p){
 set_sprite_tile(count,t);set_sprite_prop(count,p); move_sprite(count,x+4,y+12);count++;
}
void hide(void){while(count<40){move_sprite(count,0,0);count++;}count=0;}
const int8_t sine[]={0,6,11,15,16,15,11,6,0,-6,-11,-15,-16,-15,-11,-6};
const W bell[]={1394,1547,1644,1723,1798,1846,1885,1923,1949};
void flare(U x,U y,U clock,U p,U bold){
 U j,k,d,inner,outer,fade;
 if(clock>54)return;
 y+=((W)clock*clock>>7);
 inner=clock;
 if(bold)inner+=clock/3;
 outer=inner+(clock>>1);
 if(clock<20)fade=8;
 else if(clock<34)fade=5;
 else fade=7;
 for(j=0;j<16;j++){
  k=(j&1)?inner:outer;
  d=fade;
  if(bold){
   k+=clock/3;
   if(clock<24)d=(j&1)?11:8;
   else if(clock<38)d=(j&1)?5:12;
   else if(clock<48)d=6;
  }
  if(p&64)k>>=1;
  U sx=x+(((I)sine[j]*k)>>4);
  U sy=y+(((I)sine[(j+4)&15]*k)>>4);
  if((p&64) && (sy<51 || sy>85 || (sx>28 && sx<132)))continue;
  obj(sx,sy,d,(j&1)?(p&135):(p&128));
 }
}
enum {TITLE,DROP,FLASH,LOST,WON};
U screenID,stage,tick,keys,tap,old,px,py,fuel,powder,lift,hit,radius,miss;
W score,best;
I fy;
/* Lanterns on a common line form pairs. Only the first two pairs in
   the last field are wired. All coordinates here are in tiles. */
const U lamps[3][16]={
 {2,8,6,8,8,13,12,13,14,9,18,9,3,14,16,4},
 {3,6,7,6,13,7,17,7,2,13,6,13,12,14,16,14},
 {2,11,6,11,14,11,18,11,10,7,5,4,16,5,10,14}
};
const U dust[3][10]={
 {48,32,103,48,66,68,30,86,130,96},
 {110,32,66,46,93,73,31,79,126,92},
 {56,28,102,42,63,62,104,76,29,62}
};
const U quota[]={4,6,7};
const U wiring[]={6,8,4};
const U radiusByPowder[]={15,27,39,51,63,70};
U sx[5],sy[5],taken[5],on[8],dx[16],dy[16];
const U *field;
void lamp(U i,U lit){lantern(field[i*2],field[i*2+1],lit);}
void measure(void){
 U i;
 radius=radiusByPowder[powder];
 for(i=0;i<16;i++){
  dx[i]=((I)sine[i]*radius)>>4;
  dy[i]=((I)sine[(i+4)&15]*radius)>>4;
 }
}
void preview(void){
 U i,n,next[8];
 I x,y;
 W r2=(W)radius*radius;
 n=0;
 for(i=0;i<8;i++){
  x=(I)(field[2*i]*8)-px;y=(I)(field[2*i+1]*8)-py;
  next[i]=(x*x+y*y<=r2);
 }
 for(i=0;i<wiring[stage];i+=2)next[i]=next[i+1]=(next[i]|next[i+1]);
 for(i=0;i<8;i++){
  n+=next[i];
  if(on[i]!=next[i]){on[i]=next[i];lamp(i,on[i]);}
 }
 if(hit!=n){
  hit=n;
  line(5,0,n>=quota[stage]?"GO!":"AIM",n>=quota[stage]?2:1);
  if(n>=quota[stage] && hit<quota[stage])chime(bell[8],0x72);
  cell(9,0,48+n,n>=quota[stage]?2:1);
 }
}
void hud(void){
 line(1,0,"1/3",3);cell(1,0,49+stage,3);
 cell(10,0,62,2);cell(11,0,48+quota[stage],2);
 digits(15,0,score,3);
 line(0,17,"A KICK 2     B BURST",2);
 cell(7,17,48+fuel,3);
}
void launch(void){
 U i;
 screenID=DROP;tick=powder=lift=miss=0;hit=99;fuel=2;
 px=80;py=18;fy=py*256;
 field=lamps[stage];
 skyline();
 for(i=0;i<8;i++){
  on[i]=0;lamp(i,0);
  if(i<wiring[stage] && !(i&1)){
   cell(field[i*2]+1,field[i*2+1]-1,105,1);
   cell(field[i*2]+2,field[i*2+1]-1,105,1);
  }
 }
 for(i=0;i<5;i++){taken[i]=0;sy[i]=dust[stage][i*2+1];}
 hud();measure();preview();chime(bell[stage+2],0xa3);
}
void title(void){
 U i,j;
 skyline();
 for(i=0;i<18;i++)for(j=0;j<3;j++)cell(i+1,j+3,128+i*3+j,i<8?3:1);
 line(3,1,"+ NIGHT FEST +",2);
 lantern(2,8,2);lantern(18,8,2);
 line(4,7,"LIGHT LAMPS!",3);
 line(4,9,"STAR + RANGE",2);
 line(2,11,"A KICK  B ON GO!",3);
 line(5,14,"< START =",2);
 line(5,17,"BEST",1);digits(10,17,best,3);
}
void showTitle(void){
 if(tap&J_START){score=stage=0;launch();return;}
 flare(16,64,tick&63,193,0);flare(144,64,(tick+30)&63,197,0);
 if((tick&63)==1)chime(bell[3+(tick>>6)],0x52);
 if(!(tick&31))line(5,14,"< START =",(tick&32)?3:2);
}
void burst(void){
 U i;
 screenID=FLASH;tick=0;
 line(5,0,"LIT",3);
 if(miss){
  hit=0;
  cell(9,0,48,1);
  for(i=0;i<8;i++){on[i]=0;lamp(i,0);}
  boom(0x94);
 }else{
  boom(0xf5);
  chime(bell[hit],0xb4);
 }
 if(hit>=quota[stage]){
  score+=hit*hit*10+powder*25+fuel*50;
  digits(15,0,score,3);
  if(score>best)best=score;
 }
 fill_bkg_rect(0,17,20,1,0);
 line(5,17,miss?"FUSE OUT":hit>=quota[stage]?"BEAUTIFUL!":"TOO FEW",hit>=quota[stage]?3:1);
}
void drop(void){
 U i,c;
 I v,ox,oy;
 if(tap&J_B){burst();return;}
 if((tap&J_A)&&fuel&&!lift&&py>19){
  fuel--;lift=18;cell(7,17,48+fuel,3);chime(1550,0xa3);
 }
 if((keys&J_LEFT)&&px>7)px--;
 if((keys&J_RIGHT)&&px<153)px++;
 v=76+powder*24;
 if(keys&J_DOWN)v+=92;
 if(keys&J_UP)v-=24;
 if(lift){
  v=-(I)lift*50;lift--;
  if(!(lift&3))chime(1880-lift*14,0x81);
 }
 fy+=v;
 if(fy<4096){fy=4096;lift=0;}
 py=fy>>8;
 if(py>=126){miss=1;burst();return;}
 for(i=0;i<5;i++){
  if(taken[i])continue;
  c=((tick+i*33)>>1)&63;
  if(c>31)c=63-c;
  sx[i]=dust[stage][i*2]+(c>>1)-8;
  ox=(I)sx[i]-px;oy=(I)sy[i]-py;
  if(ox*ox+oy*oy<=100){
   taken[i]=1;powder++;measure();chime(bell[powder+2],0xb3);
   cell(9,17,111,2);cell(10,17,48+powder,2);
  }
 }
 preview();
 obj(px,py,0,3);obj(px,py-8,(tick&4)?1:2,lift?1:0);
 for(i=0;i<5;i++)if(!taken[i])obj(sx[i],sy[i],3+(((tick>>3)+i)&1),1);
 for(i=0;i<16;i++){
  U a=px+dx[i],b=py+dy[i];
  if(a<160 && b>=9 && b<135)obj(a,b,((i+(tick>>2))&3)?6:5,hit>=quota[stage]?1:5);
 }
 for(i=0;i<3;i++)if(py>20+i*5)obj(px+(((tick>>1)+i*3)&7)-4,py-14-i*5,7,lift?1:0);
}
void fireworks(void){
 U i;
 if(!miss){
  flare(px,py,tick,hit>=quota[stage]?1:5,1);
  if(tick>6)flare(px,py,tick-7,5,0);
  for(i=0;i<8;i++){
   U age=tick-3*(i+1);
   if(on[i] && age<21)obj(field[2*i]*8+(i&1?1:-1)*(age/3),field[2*i+1]*8-6-age,age<10?11:5,1);
  }
  if(tick<25 && !(tick%3)){
   i=tick/3-1;
   if(on[i]){lamp(i,2);chime(bell[i+1],0x91);}
  }
 }else{
  if(tick<32 && !(tick&7))chime(bell[3-(tick>>3)],0x83);
 }
 if(tick>=58 || (tick>26 && tap&J_START)){
  if(hit>=quota[stage] && stage<2){stage++;launch();return;}
  screenID=hit>=quota[stage]?WON:LOST;
  fill_bkg_rect(3,2,14,1,0);
  if(screenID==WON){
   line(3,2,"FESTIVAL CLEAR",3);
   line(0,17,"    START  AGAIN    ",2);
  }else{
   line(5,2,"LIGHT MORE!",1);
   line(0,17,"    START  RETRY    ",3);
   chime(1110,0x95);
  }
  tick=0;
 }
}
void main(void){
 DISPLAY_OFF;
 cpu_fast();
 NR52_REG=0x80;NR50_REG=0x77;NR51_REG=0xff;
 set_bkg_palette(0,8,paper);set_sprite_palette(0,8,sparks);
 tiles();title();
 SHOW_BKG;SHOW_SPRITES;DISPLAY_ON;
 while(1){
  vsync();
  keys=joypad();tap=keys&~old;old=keys;
  tick++;
  switch(screenID){
   case TITLE:showTitle();break;
   case DROP:drop();break;
   case FLASH:fireworks();break;
   default:
    if(screenID==WON){
     flare(34,68,tick&63,129,1);flare(126,66,(tick+32)&63,133,1);
     if(!(tick&31))chime(bell[(tick>>5)+1],0x94);
    }
    if(tap&J_SELECT){screenID=TITLE;title();}
    else if(tap&J_START){if(screenID==WON)score=stage=0;launch();}
    break;
  }
  hide();
 }
}
