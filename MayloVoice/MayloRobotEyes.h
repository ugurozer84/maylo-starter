#pragma once
// Native, allocation-free adaptation of the user's robot-eyes.js (15 modes).
// All coordinates follow the original 280x280 artwork; captions retain 40px.
#include <cmath>
#include <algorithm>
#include <initializer_list>
#include <cstdint>
#include <cstring>
namespace MayloEyes {
constexpr float Pi=3.14159265358979323846f;
constexpr uint16_t rgb(unsigned r,unsigned g,unsigned b){return ((r&248)<<8)|((g&252)<<3)|(b>>3);}
constexpr uint16_t Orange=rgb(255,120,32), Highlight=rgb(220,255,255), Pink=rgb(255,48,79);
inline bool eq(const char* a,const char* b){return a&&std::strcmp(a,b)==0;}
inline float clamp(float v,float lo,float hi){return v<lo?lo:v>hi?hi:v;}
inline float square(float v){return v*v;}
inline float fourth(float v){float q=v*v;return q*q;}
inline float fraction(float v){return v-std::floor(v);}
enum Mode:uint8_t{Neutral,Happy,Sad,Angry,Surprised,Sleepy,Love,Curious,Scared,Bored,Wink,Thinking,Secretary,Dancing,Sulking,Fortune};
inline Mode mode(const char* e){
 if(eq(e,"fortune"))return Fortune;
 if(eq(e,"happy")||eq(e,"laugh"))return Happy;
 if(eq(e,"sad")||eq(e,"efkar")||eq(e,"cry"))return Sad;
 if(eq(e,"angry"))return Angry;
 if(eq(e,"surprised")||eq(e,"surprise")||eq(e,"sneeze"))return Surprised;
 if(eq(e,"sleepy")||eq(e,"sleep")||eq(e,"sleeping"))return Sleepy;
 if(eq(e,"love")||eq(e,"hearts")||eq(e,"shy"))return Love;
 if(eq(e,"curious")||eq(e,"listen")||eq(e,"listening"))return Curious;
 if(eq(e,"scared")||eq(e,"worried")||eq(e,"fear")||eq(e,"dizzy")||eq(e,"drunk"))return Scared;
 if(eq(e,"bored"))return Bored;
 if(eq(e,"wink")||eq(e,"mischief"))return Wink;
 if(eq(e,"thinking")||eq(e,"think")||eq(e,"confused"))return Thinking;
 if(eq(e,"secretary")||eq(e,"meeting"))return Secretary;
 if(eq(e,"dancing")||eq(e,"dance")||eq(e,"music")||eq(e,"party"))return Dancing;
 if(eq(e,"sulking")||eq(e,"sulk")||eq(e,"trip"))return Sulking;
 return Neutral;
}
inline const char* name(Mode m){static const char* const names[]={"neutral","happy","sad","angry","surprised","sleepy","love","curious","scared","bored","wink","thinking","secretary","dancing","sulking","fortune"};return names[unsigned(m)<16?unsigned(m):0];}
struct Point{float x,y;};
// No sprites, arrays of animation frames, JavaScript VM, or per-frame heap.
template<class Canvas> struct Pen {
 Canvas& c; float dx=0,dy=0,angle=0,cs=1,sn=0; uint16_t bg=0;
 explicit Pen(Canvas& canvas):c(canvas){}
 void transform(float x,float y,float a){dx=x;dy=y;angle=a;cs=std::cos(a);sn=std::sin(a);}
 Point at(float x,float y)const{float ax=x-140,ay=y-119;return {160+.95f*(140+dx+ax*cs-ay*sn-140),99+.95f*(dy+ax*sn+ay*cs)};}
 static int round(float v){return int(std::lround(v));}
 void triangle(Point a,Point b,Point d,uint16_t col){a=at(a.x,a.y);b=at(b.x,b.y);d=at(d.x,d.y);c.fillTriangle(round(a.x),round(a.y),round(b.x),round(b.y),round(d.x),round(d.y),col);}
 void dot(float x,float y,float r,uint16_t col){Point p=at(x,y);c.fillCircle(round(p.x),round(p.y),std::max(1,round(r*.95f)),col);}
 void line(float x,float y,float xx,float yy,uint16_t col=Orange,float width=5){
  Point a=at(x,y),b=at(xx,yy);float vx=b.x-a.x,vy=b.y-a.y,len=std::sqrt(vx*vx+vy*vy),r=width*.475f;
  if(len<.01f){dot(x,y,width/2,col);return;}float nx=-vy*r/len,ny=vx*r/len;
  c.fillTriangle(round(a.x+nx),round(a.y+ny),round(b.x+nx),round(b.y+ny),round(b.x-nx),round(b.y-ny),col);
  c.fillTriangle(round(a.x+nx),round(a.y+ny),round(b.x-nx),round(b.y-ny),round(a.x-nx),round(a.y-ny),col);
  if(width>=3){c.fillCircle(round(a.x),round(a.y),std::max(1,round(r)),col);c.fillCircle(round(b.x),round(b.y),std::max(1,round(r)),col);}
 }
 void quad(float x,float y,float cx,float cy,float xx,float yy,uint16_t col,float width){float px=x,py=y;for(int i=1;i<=20;i++){float u=i/20.f,v=1-u,ax=v*v*x+2*v*u*cx+u*u*xx,ay=v*v*y+2*v*u*cy+u*u*yy;line(px,py,ax,ay,col,width);px=ax;py=ay;}}
 void ellipse(float x,float y,float rx,float ry,uint16_t col,float width=0){Point prev={x+rx,y};for(int i=1;i<=32;i++){float a=i*2*Pi/32;Point p={x+rx*std::cos(a),y+ry*std::sin(a)};if(width)line(prev.x,prev.y,p.x,p.y,col,width);else triangle({x,y},prev,p,col);prev=p;}}
 void rr(float x,float y,float w,float h,float r,uint16_t col=Orange,float outline=0){
  r=clamp(r,0,std::min(w,h)/2);
  if(std::fabs(angle)<.001f){
   Point a=at(x,y);int xx=round(a.x),yy=round(a.y),ww=std::max(1,round(w*.95f)),hh=std::max(1,round(h*.95f)),rr=std::max(0,round(r*.95f));
   if(!outline)c.fillRoundRect(xx,yy,ww,hh,rr,col);
   else{int thick=std::max(1,round(outline*.95f));for(int k=-thick/2;k<(thick+1)/2;k++)c.drawRoundRect(xx+k,yy+k,std::max(1,ww-2*k),std::max(1,hh-2*k),std::max(0,rr-k),col);}
   return;
  }
  Point points[24];int count=0;
  for(int j=0;j<4;j++){float cx=x+(j==0||j==3?w-r:r),cy=y+(j<2?r:h-r);for(int k=0;k<6;k++){float a=(-Pi/2+j*Pi/2)+k*Pi/10;
   cx=x+(j<2?w-r:r);cy=y+(j==0||j==3?r:h-r);
   points[count++]={cx+r*std::cos(a),cy+r*std::sin(a)};
  }}
  for(int i=0;i<count;i++){Point a=points[i],b=points[(i+1)%count];if(outline)line(a.x,a.y,b.x,b.y,col,outline);else triangle({x+w/2,y+h/2},a,b,col);}
 }
 void heart(float x,float y,float size,float sy=1,uint16_t col=Pink){
  // Two cubic Bezier lobes, same control points as the supplied artwork.
  const Point ends[2][4]={{{0,30},{-65,-9},{-25,-55},{0,-24}},{{0,-24},{25,-55},{65,-9},{0,30}}};
  float scale=size/60;Point prev={x,y+30*scale*sy};
  for(const auto& curve:ends)for(int j=1;j<=16;j++){float u=j/16.f,v=1-u;Point q={x+(v*v*v*curve[0].x+3*v*v*u*curve[1].x+3*v*u*u*curve[2].x+u*u*u*curve[3].x)*scale,y+(v*v*v*curve[0].y+3*v*v*u*curve[1].y+3*v*u*u*curve[2].y+u*u*u*curve[3].y)*scale*sy};triangle({x,y},prev,q,col);prev=q;}
 }
};
struct Animation {
 Mode previous=Neutral;uint32_t changedAt=0;bool initialized=false;uint32_t drawMicros=0,maxDrawMicros=0;
 float clock(Mode m,uint32_t now){if(!initialized||m!=previous||now<changedAt){previous=m;changedAt=now;initialized=true;}return uint32_t(now-changedAt)/1000.f;}
};
template<class Canvas> void draw(Canvas& canvas,Animation& anim,const char* expression,float look,float speech,uint32_t now){
 const Mode m=mode(expression);const float t=anim.clock(m,now);auto s=[](float a){return std::sin(a);};
 uint16_t bg=m==Angry?rgb(unsigned(145+18*s(t*2)),8,20):0;
 canvas.fillScreen(bg);canvas.setClipRect(0,15,320,185);
 Pen<Canvas> p(canvas);p.bg=bg;
 float dx=clamp(look,-1,1)*4,dy=0,rot=0;
 if(m==Happy){dy=-16*std::fabs(s(t*4.5f));dx+=4*s(t*4.5f);rot=.09f*s(t*4.5f);}
 if(m==Sad)dy=5+2*s(t*1.4f);
 if(m==Angry){float burst=fourth(std::max(0.f,s(t*3)));dx+=(.6f+1.8f*burst)*s(t*38);dy=burst*s(t*31);}
 if(m==Curious){dx+=8*s(t*1.4f);rot=.07f*s(t*1.4f);}
 if(m==Scared)dx+=2*s(t*32);
 float gaze=std::tanh(2.8f*s(t*1.05f));
 if(m==Thinking||m==Fortune){dx+=10*gaze;dy=-10+1.5f*s(t*2.1f);rot=.035f*gaze;}
 if(m==Sulking){dx=-13;dy=4+2*s(t*1.4f);rot=-.06f;}
 if(m==Secretary){dx=2*s(t*1.3f);dy=1.5f*s(t*1.8f);}
 if(m==Dancing){dx=14*s(t*4);dy=-10*std::fabs(s(t*4));rot=.13f*s(t*4);}
 p.transform(dx,dy,rot);
 const bool dizzy=eq(expression,"dizzy")||eq(expression,"drunk"),efkar=eq(expression,"efkar");
 float phase=std::fmod(t,4.6f),blink=phase>4.3f?s((phase-4.3f)/.3f*Pi):0;
 for(int i=0;i<2;i++){
  float x=i?157:65,cx=x+30,eh=76,cy=119,ew=60;
  if(m==Surprised){float opening=1-std::exp(-t*7);ew=eh=64+20*opening+2*s(t*2);}
  if(m==Sleepy){eh=6+6*(.5f+.5f*s(t*.95f));cy=125;}
  if(m==Bored)eh=30;
  if(m==Curious)eh=i?86:53;
  if(m==Scared){ew=52;eh=94;}
  if(m==Thinking||m==Fortune){eh=70+3*s(t*2.1f+i*.3f);ew=62;cy=116;}
  if(m==Fortune){eh=48+2*s(t*2.1f+i*.3f);ew=58;cy=87;}
  if(m==Sulking){eh=30;cy=124;}
  if(m==Secretary){eh=47+3*s(t*1.6f);ew=38;cy=115;}
  if(m==Dancing)eh=65+12*s(t*4+i*Pi/2);
  if(m==Wink&&i==1)eh*=1-.94f*fourth(std::max(0.f,s(t*2)));
  eh=std::max(5.f,eh*(1-.93f*blink));
  if(dizzy){float px=cx,py=119;for(int k=1;k<=48;k++){float a=k*.32f+t,r=k*.46f,xx=cx+std::cos(a)*r,yy=119+std::sin(a)*r;p.line(px,py,xx,yy,Orange,3);px=xx;py=yy;}continue;}
  if(m==Love){float pulse=1+.07f*s(t*4);p.heart(cx,119,64*pulse,1-.9f*blink);p.dot(cx-14,97,5,Highlight);}
  else if(m==Happy)p.quad(x+6,127,cx,84+blink*35,x+54,127,Orange,17);
  else{
   p.rr(cx-ew/2,cy-eh/2,ew,eh,m==Surprised?std::min(ew,eh)/2:std::min(25.f,eh/2),m==Angry?rgb(255,250,243):Orange);
   if(m==Angry||m==Sad){float y1=m==Angry?(i?117:94):(i?88:108),y2=m==Angry?(i?94:117):(i?108:88);p.triangle({x-2,72},{x+62,72},{x+62,y2},bg);p.triangle({x-2,72},{x+62,y2},{x-2,y1},bg);}
   if(eh>30&&m!=Angry){float hy=cy-eh/2+19;if(m==Sad)hy=120;if(m==Thinking||m==Fortune)hy=cy-eh/2+12;p.dot(cx+((m==Thinking||m==Fortune)?14*gaze:m==Secretary?7*std::tanh(2*s(t*1.3f)):-12),hy,m==Surprised?8:std::min(5.5f,eh/9),Highlight);}
  }
 }
 if(m==Sad){float q=fraction(t*.55f);p.dot(210,153+q*27,4*(1-q),rgb(141,232,238));}
 if(m==Secretary){
  uint16_t frame=rgb(198,170,126);
  for(int x:{95,187}){p.rr(x-38,82,76,69,19,frame,9);p.line(x-25,93,x-17,90,rgb(101,129,138),2);}
  p.line(133,103,140,100,frame,8);p.line(140,100,149,103,frame,8);p.line(56,98,44,94,frame,7);p.line(44,94,42,114,frame,7);p.line(225,98,238,94,frame,7);p.line(238,94,240,114,frame,7);
  p.dot(58,101,2.2f,rgb(242,227,198));p.dot(224,101,2.2f,rgb(242,227,198));
  float cycle=std::fmod(t,5.6f);int row=std::min(1,int(cycle/2.4f));float progress=clamp((cycle-row*2.4f)/1.8f,0,1),fade=cycle>4.8f?clamp((5.6f-cycle)/.8f,0,1):1;
  for(int j=0;j<2;j++){float amount=clamp((cycle-j*2.4f)/1.8f,0,1),px=99,py=199+j*17;for(int k=1;k<=int(54*amount);k++){float xx=99+k*1.25f,yy=199+j*17+2.3f*s(k*1.7f)+.8f*s(k*.6f);p.line(px,py,xx,yy,rgb(unsigned(216*fade),unsigned(243*fade),unsigned(244*fade)),1.8f);px=xx;py=yy;}}
  float px=99+67.5f*progress,py=199+row*17+2.3f*s(54*progress*1.7f),a=.50f+.045f*s(t*9),vx=s(a),vy=-std::cos(a);
  p.line(px+vx*8,py+vy*8,px+vx*37,py+vy*37,rgb(255,208,107),6);p.line(px+vx*38,py+vy*38,px+vx*42,py+vy*42,rgb(239,151,151),6);p.line(px,py,px+vx*7,py+vy*7,rgb(229,189,139),3);
 }
 if(m==Thinking)p.quad(131,166,141,173,151,164,Orange,3);
 if(m==Sulking){p.line(78,101,116,107);p.line(163,107,201,101);p.quad(128,178,139,166,151,178,Orange,5);p.dot(66,151,10,rgb(63,27,25));p.dot(214,151,10,rgb(63,27,25));}
 // Efkar keeps this set's sad eyes; cigarette and smoke sit below/right of them.
 if(efkar){p.quad(125,180,140,168,154,180,Orange,4);p.line(151,183,184,198,rgb(215,225,230),7);p.line(151,183,159,187,rgb(216,160,84),7);p.dot(187,200,3,rgb(255,65,24));for(int j=0;j<3;j++){float q=fraction(t*.20f+j/3.f);p.quad(211+4*s(q*8),190-q*43,222,178-q*43,214+6*s(q*7),170-q*43,rgb(75,80,84),2);}}
 // Mouth movement follows the actual output envelope, while the eyes keep emotion.
 if(speech>.025f&&m!=Sleepy&&m!=Secretary&&m!=Surprised&&!efkar)p.rr(131,172,22,4+clamp(speech,0,1)*15,5,Orange);
 if(m==Fortune){
  const uint16_t violet=rgb(177,115,245),rim=rgb(202,172,255);
  p.triangle({84,53},{140,7},{192,53},rgb(58,27,97));p.line(80,54,199,54,violet,7);
  p.dot(143,30,4,Orange);p.line(143,20,143,39,Orange,2);p.line(133,30,153,30,Orange,2);
  p.dot(140,155,42,rim);p.dot(140,155,39,rgb(43,53,111));p.dot(132,148,30,rgb(68,77,149));p.dot(126,135,8,Highlight);
  for(int j=0;j<3;j++){float a=t*.9f+j*2.1f;p.dot(140+24*std::cos(a),155+20*std::sin(a),3,violet);}
  p.line(109,202,171,202,violet,5);p.line(117,197,163,197,rim,3);
 }
 p.transform(0,0,0);
 if(m==Love)for(int j=0;j<7;j++){float q=fraction(t*.23f+j/7.f),x=28+j*36+7*s(t*1.8f+j),y=242-q*210;if(y<65||y>172||x<50||x>230){float alpha=std::max(0.f,s(q*Pi))*.85f;p.heart(x,y,9+5*square(s(j+2)),1,rgb(unsigned(255*alpha),unsigned(48*alpha),unsigned(79*alpha)));}}
 if(m==Angry){uint16_t ink=rgb(255,240,221);float pulse=1+.07f*s(t*5);for(int side:{-1,1}){p.line(228+side*16*pulse,58-4*pulse,228+side*7*pulse,58-5*pulse,ink,4);p.line(228+side*7*pulse,58-5*pulse,228+side*5*pulse,58-16*pulse,ink,4);p.line(228+side*16*pulse,58+5*pulse,228+side*7*pulse,58+7*pulse,ink,4);p.line(228+side*7*pulse,58+7*pulse,228+side*5*pulse,58+16*pulse,ink,4);}
  for(int j=0;j<22;j++){float a=j*2*Pi/22+.035f*s(j*7),phase=fraction(t*2.5f+j*.173f),r=176-phase*64,len=15+22*(.5f+.5f*s(j*4));p.line(140+std::cos(a)*(r+len),132+std::sin(a)*(r+len),140+std::cos(a)*r,132+std::sin(a)*r,rgb(255,170,145),j%4?1.7f:3);}}
 if(m==Thinking){p.rr(94,190,92,8,4,rgb(48,37,30));float q=std::fmod(t,9.6f)/9.6f;p.rr(94,190,8+84*(.5f-.5f*std::cos(q*Pi)),8,4);}
 if(m==Surprised)p.ellipse(140,185,10,14,Orange,5);
 if(m==Sleepy)for(int j=0;j<3;j++){float q=fraction(t*.25f+j/3.f),x=208+q*35,y=93-q*66,z=9+q*6;p.line(x,y,x+z,y,Highlight,2);p.line(x+z,y,x,y+z,Highlight,2);p.line(x,y+z,x+z,y+z,Highlight,2);}
 if(m==Happy)for(int j=0;j<6;j++){float a=j*Pi/3+t*.35f,x=140+std::cos(a)*108,y=118+std::sin(a)*88,r=3+4*square(.5f+.5f*s(t*6+j));p.line(x-r,y,x+r,y,Highlight,2);p.line(x,y-r,x,y+r,Highlight,2);}
 if(m==Dancing)for(int i=0;i<2;i++){float x=i?237:35,y=178+7*s(t*4+i);p.line(x,y,x,y-23,Highlight,3);p.line(x,y-23,x+12,y-26,Highlight,3);p.dot(x-4,y,5,Highlight);}
 canvas.clearClipRect();
}
} // namespace MayloEyes
