// lake-at-dawn renderer: scene t0 t1 seed text.raw(meta) -> rgb24
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define W 1080
#define H 1920
#define WL 1340
#define FPS 30
typedef struct{float r,g,b;}C;
static C mk(float r,float g,float b){C c={r,g,b};return c;}
static C mix(C a,C b,float t){return mk(a.r+(b.r-a.r)*t,a.g+(b.g-a.g)*t,a.b+(b.b-a.b)*t);}
static float cl(float x){return x<0?0:x>1?1:x;}
static float ss(float a,float b,float x){x=cl((x-a)/(b-a));return x*x*(3-2*x);}
static unsigned hsh(int x,int y,int s){unsigned h=x*374761393u+y*668265263u+s*2147483647u;h=(h^(h>>13))*1274126177u;return h^(h>>16);}
static float rn(int x,int y,int s){return (hsh(x,y,s)&0xffffff)/16777216.f;}
static float n1(float x,int s){int i=floorf(x);float f=x-i;f=f*f*(3-2*f);return rn(i,0,s)*(1-f)+rn(i+1,0,s)*f;}
static float n2(float x,float y,int s){int i=floorf(x),j=floorf(y);float f=x-i,g=y-j;f=f*f*(3-2*f);g=g*g*(3-2*g);
 return (rn(i,j,s)*(1-f)+rn(i+1,j,s)*f)*(1-g)+(rn(i,j+1,s)*(1-f)+rn(i+1,j+1,s)*f)*g;}
static float fb1(float x,int s,int o){float a=.5,v=0;for(int i=0;i<o;i++){v+=a*n1(x,s+i);x*=2.07;a*=.5;}return v;}
static float fb2(float x,float y,int s){float a=.5,v=0;for(int i=0;i<5;i++){v+=a*n2(x,y,s+i);x*=2.03;y*=2.03;a*=.5;}return v;}
static C pal(C a,C b,C c,float p){return p<.45f?mix(a,b,p/.45f):mix(b,c,(p-.45f)/.55f);}
static float phase(float t){return .45f*ss(2,15,t)+.55f*ss(14.5,20.5,t);}
#define TW 2400
static float ridge[4][TW];
static float cloud[H/4+2][TW/4];
int main(int ac,char**av){
 int f0=atoi(av[1]),f1=atoi(av[2]),seed=atoi(av[3]);
 FILE*tf=fopen(av[4],"rb");int nl;fread(&nl,4,1,tf);
 int ty[16],th[16];float ta[16],tb[16];unsigned char*tm[16];
 for(int i=0;i<nl;i++){fread(&ty[i],4,1,tf);fread(&th[i],4,1,tf);fread(&ta[i],4,1,tf);fread(&tb[i],4,1,tf);tm[i]=malloc(W*th[i]*2);fread(tm[i],1,W*th[i]*2,tf);}
 for(int x=0;x<TW;x++){
  ridge[0][x]=1175-330*powf(fb1(x/430.f,seed+10,7),1.15f)-0;
  ridge[1][x]=1235-260*fb1(x/330.f,seed+30,7);
  ridge[2][x]=1300-190*fb1(x/260.f,seed+50,6);
  ridge[3][x]=1322-26*fb1(x/200.f,seed+70,3);
 }
 // pines on the shore
 for(int k=0;k<230;k++){
  float xc=rn(k,1,seed+90)*TW,cx=430,u=n1(xc/170.f,seed+95);
  float h=(28+95*u)*(0.55f+.6f*rn(k,2,seed+90)),w=h*.2f+3;
  if(fabsf(xc-cx)<64)continue;
  for(int x=xc-w;x<=xc+w;x++)if(x>=0&&x<TW){float d=fabsf(x-xc)/w;float y=1325-h*(1-powf(d,.8f))+ (rn(x,k,7)-.5f)*h*.09f*(d>.1f);if(y<ridge[3][x])ridge[3][x]=y;}
 }
 for(int x=0;x<TW;x++){float d=fabsf(x-430.f);if(d<34){float y=1281+d*.72f;if(y<ridge[3][x])ridge[3][x]=y;} if(x>444&&x<452&&ridge[3][x]>1276)ridge[3][x]=1276;}
 for(int y=0;y<H/4+2;y++)for(int x=0;x<TW/4;x++)cloud[y][x]=ss(.47,.78,fb2(x/62.f,y/13.f,seed+120));
 float*B=malloc(sizeof(float)*3*W*(WL+4));unsigned char*O=malloc(W*H*3);
 for(int f=f0;f<f1;f++){
  float t=f/(float)FPS,p=phase(t),sun=ss(.45,1,p);
  C top=pal(mk(7,10,28),mk(24,34,74),mk(52,88,138),p),mid=pal(mk(14,22,50),mk(58,62,112),mk(134,138,172),p),
    low=pal(mk(26,38,72),mk(146,104,134),mk(248,176,128),p),hor=pal(mk(36,50,86),mk(206,140,136),mk(255,216,156),p);
  C lc[4]={pal(mk(20,29,58),mk(92,78,118),mk(168,128,142),p),pal(mk(14,21,44),mk(58,56,94),mk(106,88,116),p),
           pal(mk(9,14,31),mk(33,37,66),mk(58,57,84),p),pal(mk(4,7,16),mk(11,15,30),mk(20,24,38),p)};
  float sx=640,sy=1215-225*ss(14.5,24,t);
  float win=ss(4.5,4.9,t)*(1-.35f*sun),sh=9*t;
  float off[4]={2*t,4*t,6*t,sh};
  #define ROW(yy) (B+(yy)*W*3)
  for(int y=0;y<WL+4;y++){float v=y/1180.f;C s=v<.45f?mix(top,mid,v/.45f):v<.8f?mix(mid,low,(v-.45f)/.35f):mix(low,hor,cl((v-.8f)/.2f));
   float ca=.75f*ss(120,520,y)*(1-ss(980,1120,y))*.55f;
   for(int x=0;x<W;x++){C c=s;
    float dx=x-sx,dy=(y-sy),d=sqrtf(dx*dx+dy*dy);
    float cxx=(x+t*7+100)/4.f,cyy=y/4.f;int ci=cxx,cj=cyy;float fx=cxx-ci,fy=cyy-cj;
    float cv=((cloud[cj][ci]*(1-fx)+cloud[cj][ci+1]*fx)*(1-fy)+(cloud[cj+1][ci]*(1-fx)+cloud[cj+1][ci+1]*fx)*fy)*ca;
    C cc=mix(mix(s,mk(120,130,170),.13f),mk(255,186,150),cl(p*1.0f)*(.35f+.5f*expf(-d/520)));
    c=mix(c,cc,cv);
    float g=sun*(.62f*expf(-d/150)+.34f*expf(-d/480));c.r+=g*150;c.g+=g*105;c.b+=g*48;
    float disc=sun*cl((46-d)/2.f+.5f);c=mix(c,mk(345,300,225),disc);
    for(int k=0;k<4;k++){float xx=x+off[k];int i=xx;float fr=xx-i;float h=ridge[k][i]*(1-fr)+ridge[k][i+1]*fr;float a=cl(y-h+.5f);
     if(a>0){C l=lc[k];if(k<3){float m=ss(k==0?930:k==1?1060:1190,k==0?1230:k==1?1280:1345,y);l=mix(l,hor,m*(.62f-.14f*k)*(.35f+.65f*p));
       float rg=sun*expf(-fabsf(dx)/260)*.22f*(1-k*.25f);l.r+=rg*150;l.g+=rg*90;l.b+=rg*30;}
      c=mix(c,l,a);}}
    float wx=x+sh-430,wy=y-1312; // window
    if(win>0&&fabsf(wx)<110&&fabsf(wy)<110){float q=cl(7.5f-fabsf(wx+8))*cl(8.5f-fabsf(wy));c=mix(c,mk(255,206,120),q*win);
      float e=expf(-sqrtf((wx+8)*(wx+8)+wy*wy)/20)*win*.5f*ss(110,60,fabsf(wx));c.r+=e*150;c.g+=e*92;c.b+=e*30;}
    float*b=ROW(y)+x*3;b[0]=c.r;b[1]=c.g;b[2]=c.b;}
  }
  float st=cl(1-p*2.3f);
  if(st>0)for(int k=0;k<260;k++){float x=4+rn(k,3,seed)*(W-8),y=4+rn(k,4,seed)*1000;float m=rn(k,5,seed);float a=st*(.25f+.75f*m*m)*(1-y/1150)*(.75f+.25f*sinf(t*(1+2*m)+k));float r=.7f+1.1f*m*m;
   for(int j=-3;j<=3;j++)for(int i=-3;i<=3;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=W)continue;int bl=0;for(int q=0;q<3;q++)if(Y>=ridge[q][(int)(X+off[q])])bl=1;if(bl)continue;float dd=(X-x)*(X-x)+(Y-y)*(Y-y);float e=a*expf(-dd/(r*r))*215;float*b=ROW(Y)+X*3;b[0]+=e;b[1]+=e;b[2]+=e*1.05f;}}
  C deep=pal(mk(5,9,22),mk(26,32,60),mk(60,74,108),p);
  for(int y=0;y<H;y++){float dp=y-WL;
   for(int x=0;x<W;x++){float r,g,bl;
    if(y<WL){float*b=ROW(y)+x*3;r=b[0];g=b[1];bl=b[2];}
    else{float z=1+dp/75.f; // ripples widen toward the viewer
     float rp=sinf(dp*1.05f/sqrtf(z)-t*1.5f+3*n2(x/(90.f*z),dp/(9*z)+t*.35f,5))*.6f+(n2(x/(38.f*z)+t*.25f,dp/(4.f*z)-t*.6f,9)-.5f)*1.6f;
     float yy=WL-1-dp*.95f+rp*(1.2f+dp*.035f);float xx=x+rp*(1+dp*.02f);
     int yi=yy<0?0:yy>WL-1?WL-1:yy,xi=xx<0?0:xx>W-1?W-1:xx;float*b=ROW(yi)+xi*3;float k=.16f+.34f*cl(dp/600);
     r=b[0]*.86f*(1-k)+deep.r*k;g=b[1]*.88f*(1-k)+deep.g*k;bl=b[2]*.94f*(1-k)+deep.b*k;
     float gl=sun*expf(-fabsf(x-sx)/(34+dp*.16f))*ss(.35f,1.1f,rp)*(1-.5f*cl(dp/580));r+=gl*120;g+=gl*88;bl+=gl*48;
     float e=expf(-dp/5)*.25f;r+=(lc[1].r-r)*e;g+=(lc[1].g-g)*e;bl+=(lc[1].b-bl)*e;}
    float vg=1-.25f*powf(fabsf(y-960)/960.f,3);float n=rn(x+f*17,y,3)+rn(x,y+f*31,4)-1;
    r=r*vg+n;g=g*vg+n;bl=bl*vg+n;unsigned char*o=O+(y*W+x)*3;
    o[0]=r<0?0:r>255?255:r+.5f;o[1]=g<0?0:g>255?255:g+.5f;o[2]=bl<0?0:bl>255?255:bl+.5f;}}
  for(int i=0;i<nl;i++){float a=(ta[i]<=0?1:ss(ta[i],ta[i]+.6f,t))*(1-ss(tb[i]-.45f,tb[i],t));if(a<=0)continue;
   float rise=ta[i]<=0?0:18*(1-ss(ta[i],ta[i]+.9f,t));int ri=rise;float rf=rise-ri;
   for(int y=0;y<th[i]-1;y++){int Y=ty[i]+y+ri;if(Y<0||Y>=H)continue;for(int x=0;x<W;x++){int j=(y*W+x)*2,ju=y?j-2*W:j;
     float s=(tm[i][j+1]*(1-rf)+tm[i][ju+1]*rf)/255*a,m=(tm[i][j]*(1-rf)+tm[i][ju]*rf)/255*a;if(s+m<=.002f)continue;unsigned char*o=O+(Y*W+x)*3;
     for(int c=0;c<3;c++){float v=o[c];float sc=c==0?10:c==1?14:34;v+=(sc-v)*s*.65f;float wc=c==2?240:c==1?250:255;v+=(wc-v)*m;o[c]=v;}}}}
  fwrite(O,1,W*H*3,stdout);
 }
}
