// General nature-scene renderer. world f0 f1 params.bin text.raw sprite.raw -> rgb24 on stdout
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define W 1080
#define H 1920
#define FPS 30
#define TW 2600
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
static float *P;static float nx(){return *P++;}static C nc(){C c;c.r=nx();c.g=nx();c.b=nx();return c;}
typedef struct{int kind;float base,amp,freq,depth,fog,fogh,par,extra;int ex;C c0,c1;}Lay;
static float ridge[8][TW];static float cloud[H/4+2][TW/4];
int main(int ac,char**av){
 int f0=atoi(av[1]),f1=atoi(av[2]);static float pb[4096];FILE*pf=fopen(av[3],"rb");fread(pb,4,4096,pf);P=pb;
 int seed=nx();float pa=nx(),pz=nx();C A[5],Z[5];for(int i=0;i<5;i++)A[i]=nc();for(int i=0;i<5;i++)Z[i]=nc();
 float hz=nx();int stype=nx();float sunx=nx(),sy0=nx(),sy1=nx(),srad=nx(),sglow=nx();
 float st0=nx(),st1=nx(),cam=nx(),caw=nx(),aur=nx();
 int WL=nx();float rip=nx();int nlay=nx();Lay L[8];
 for(int i=0;i<nlay;i++){Lay*l=&L[i];l->kind=nx();l->base=nx();l->amp=nx();l->freq=nx();l->depth=nx();l->fog=nx();l->fogh=nx();l->par=nx();l->extra=nx();l->ex=nx();l->c0=nc();l->c1=nc();}
 int pt=nx();float pr0=nx(),pr1=nx();int birds=nx();
 int obj=nx(),olay=nx();float ox0=nx(),ox1=nx(),oy=nx(),os0=nx(),os1=nx(),oemi=nx();int bob=nx();float lampx=nx(),lampy=nx();int beam=nx();
 FILE*tf=fopen(av[4],"rb");int nl;fread(&nl,4,1,tf);int ty[16],th[16];float ta[16],tb[16];unsigned char*tm[16];
 for(int i=0;i<nl;i++){fread(&ty[i],4,1,tf);fread(&th[i],4,1,tf);fread(&ta[i],4,1,tf);fread(&tb[i],4,1,tf);tm[i]=malloc(W*th[i]*2);fread(tm[i],1,W*th[i]*2,tf);}
 int sw[6]={0},shh[6]={0};unsigned char*sp[6];int nm=0;
 if(obj){FILE*sf=fopen(av[5],"rb");fread(&nm,4,1,sf);for(int i=0;i<nm;i++){fread(&sw[i],4,1,sf);fread(&shh[i],4,1,sf);sp[i]=malloc(sw[i]*shh[i]*2);fread(sp[i],1,sw[i]*shh[i]*2,sf);}}
 for(int k=0;k<nlay;k++){Lay*l=&L[k];int s=seed+17*k+10;
  for(int x=0;x<TW;x++){float f=0,u=x/l->freq;
   if(l->kind==1)f=1.1f*powf(fb1(u,s,7),1.15f);
   else if(l->kind==3)f=.72f*(1-fabsf(sinf(u+1.4f*n1(u*.6f,s))))+.28f*n1(u*.8f,s+3);
   else if(l->kind==5){float n=fb1(u,s,3);f=ss(.40,.44,n)*.55f+ss(.53,.56,n)*.4f+.06f*fb1(x/16.f,s+5,3);}
   else f=fb1(u,s,2)*1.25f;
   ridge[k][x]=l->base-l->amp*f;}
  if(l->kind==2){static float g[TW];memcpy(g,ridge[k],sizeof g);int N=TW/(l->extra*.30f);
   for(int i=0;i<N;i++){float xc=rn(i,1,s)*TW,h=l->extra*(.45f+.55f*rn(i,2,s))*(.55f+.6f*n1(xc/190.f,s+4)),w=h*.21f+2;int ic=xc;float gb=g[ic>=TW?TW-1:ic]+4;
    for(int x=xc-w;x<=xc+w;x++)if(x>=0&&x<TW){float d=fabsf(x-xc)/w;float y=gb-h*(1-powf(d,.8f))+(rn(x,i,7)-.5f)*h*.08f*(d>.1f);if(y<ridge[k][x])ridge[k][x]=y;}}}
  if(l->kind==4){static float g[TW];memcpy(g,ridge[k],sizeof g);for(int i=0;i<TW*.55f;i++){float xc=rn(i,1,s)*TW,h=l->extra*(.3f+.7f*rn(i,2,s)),w=2.2f+h*.022f;int ic=xc;float gb=g[ic>=TW?TW-1:ic]+6;
    for(int x=xc-w;x<=xc+w;x++)if(x>=0&&x<TW){float d=fabsf(x-xc)/w;float y=gb-h*(1-d);if(y<ridge[k][x])ridge[k][x]=y;}}}
 }
 for(int y=0;y<H/4+2;y++)for(int x=0;x<TW/4;x++)cloud[y][x]=ss(.45,.78,fb2(x/62.f,y/13.f,seed+120));
 float*B=malloc(sizeof(float)*3*W*(H+4));unsigned char*O=malloc(W*H*3);
 int BH=WL<H?WL:H;
 for(int f=f0;f<f1;f++){float t=f/(float)FPS,p=ss(pa,pz,t);C c5[5];for(int i=0;i<5;i++)c5[i]=mix(A[i],Z[i],p);
  C top=c5[0],mid=c5[1],low=c5[2],hor=c5[3],nearc=c5[4];
  float sx=sunx,sy=sy0+(sy1-sy0)*ss(pa,pz+4,t);C gc=stype==2?mk(58,70,100):mk(150,105,48);C dc=stype==2?mk(240,240,228):mk(440,375,235);
  C lc[8];for(int k=0;k<nlay;k++)lc[k]=L[k].ex?mix(L[k].c0,L[k].c1,p):mix(mix(low,mid,.45f),nearc,L[k].depth);
  float sway=(sinf(t*1.3f)+.5f*sinf(t*2.1f+1))*.5f;
  static float hh[8][W],sl[8][W];
  for(int k=0;k<nlay;k++)for(int x=0;x<W;x++){float xx=x+L[k].par*t+8;int i=xx;float fr=xx-i;hh[k][x]=ridge[k][i]*(1-fr)+ridge[k][i+1]*fr;sl[k][x]=(ridge[k][i+7]-ridge[k][i-7])/14.f;}
  for(int y=0;y<BH;y++){float v=y/hz;C s=v<.45f?mix(top,mid,v/.45f):v<.8f?mix(mid,low,(v-.45f)/.35f):mix(low,hor,cl((v-.8f)/.2f));
   float ca=cam*ss(100,480,y)*(1-ss(hz-190,hz-50,y));
   for(int x=0;x<W;x++){C c=s;int done=0;
    float dx=x-sx,dy=y-sy,d=sqrtf(dx*dx+dy*dy);
    for(int k=nlay-1;k>=0&&!done;k--)if(L[k].kind!=4&&y>hh[k][x]+1)done=k+1;
    if(done<=1&&y<hz+60){
     if(aur>0){float yb=640+150*sinf(x/330.f+t*.12f)+90*(n1(x/170.f+t*.15f,seed+7)-.5f);float a=0;float q=yb-y;if(q>-30)a=ss(-30,25,q)*expf(-q/250);
      float ray=.35f+.65f*n1(x/16.f+t*.5f+q*.004f,seed+8)*n1(x/70.f-t*.2f,seed+9)*1.7f;a*=ray*aur;C ac=mix(mk(60,235,150),mk(130,80,220),cl(q/480));c.r+=ac.r*a*.62f;c.g+=ac.g*a*.62f;c.b+=ac.b*a*.62f;}
     if(cam>0){float cxx=(x+t*7+100)/4.f,cyy=y/4.f;int ci=cxx,cj=cyy;float fx=cxx-ci,fy=cyy-cj;
      float cv=((cloud[cj][ci]*(1-fx)+cloud[cj][ci+1]*fx)*(1-fy)+(cloud[cj+1][ci]*(1-fx)+cloud[cj+1][ci+1]*fx)*fy)*ca;
      C cc=mix(mix(s,mk(210,215,230),.16f),hor,caw*(.4f+.5f*expf(-d/520)));c=mix(c,cc,cv);}
     if(stype){float g=sglow*(.62f*expf(-d/(srad*3.2f))+.34f*expf(-d/480));c.r+=gc.r*g;c.g+=gc.g*g;c.b+=gc.b*g;
      float disc=cl((srad-d)/2.f+.5f);if(disc>0){C q=dc;if(stype==2){float m=.86f+.24f*fb2((x-sx)/30.f+9,(y-sy)/30.f+9,3);q.r*=m;q.g*=m;q.b*=m;}c=mix(c,q,disc);}}
    }
    for(int k=done>0?done-1:0;k<nlay;k++){Lay*l=&L[k];float h=hh[k][x];
     if(l->kind==4){float lift=(l->base-y)/(l->extra+1);if(lift>0){float xx=x+l->par*t+8+sway*l->extra*.16f*lift*(1+.5f*sinf(x*.01f+t));int i=xx<0?0:xx;float fr=xx-i;h=ridge[k][i]*(1-fr)+ridge[k][i+1]*fr;}}
     float a=cl(y-h+.5f);if(a<=0)continue;C q=lc[k];float dh=y-h;
     if(l->kind==3){float sh=sl[k][x]*.55f*expf(-dh/170);float r=.035f*sinf(dh*.22f+5*n1((x+l->par*t)/60.f,3)+(x+l->par*t)*.02f);float m=1-sh+r;q.r*=m;q.g*=m;q.b*=m;}
     if(l->kind==5){float m=1+.07f*sinf(y*.17f+2*n1((x+l->par*t)/90.f,4))+.05f*sinf(y*.049f);q.r*=m;q.g*=m;q.b*=m;}
     if(l->kind==1&&l->extra>0){float cap=l->extra*(.35f+1.3f*fb1((x+l->par*t)/26.f,seed+44,4))-(h-(l->base-l->amp))*.35f;float m=ss(8,-8,dh-cap);q=mix(q,mix(hor,mk(235,240,250),.5f),m*.8f);}
     if(l->fog>0){float y0=l->base-l->amp*.8f;q=mix(q,hor,ss(y0,y0+l->fogh,y)*l->fog);}
     if(stype){float rg=sglow*expf(-fabsf(dx)/280)*.17f*(1-l->depth);q.r+=rg*gc.r;q.g+=rg*gc.g;q.b+=rg*gc.b;}
     c=mix(c,q,a);}
    float*b=B+(y*W+x)*3;b[0]=c.r;b[1]=c.g;b[2]=c.b;}
  }
  #define PX(X,Y) (B+((Y)*W+(X))*3)
  float st=st0+(st1-st0)*p;
  if(st>.01f)for(int k=0;k<260;k++){float x=4+rn(k,3,seed)*(W-8),y=4+rn(k,4,seed)*(hz-60);float m=rn(k,5,seed);float a=st*(.25f+.75f*m*m)*(1-y/(hz*1.05f))*(.75f+.25f*sinf(t*(1+2*m)+k));float r=.7f+1.1f*m*m;
   if(stype&&hypotf(x-sx,y-sy)<srad+6)continue;
   for(int j=-3;j<=3;j++)for(int i=-3;i<=3;i++){int X=x+i,Y=y+j;if(X<0||Y<0||X>=W||Y>=BH)continue;int bl=0;for(int q=0;q<nlay;q++)if(Y>=hh[q][X]-1)bl=1;if(bl)continue;float dd=(X-x)*(X-x)+(Y-y)*(Y-y);float e=a*expf(-dd/(r*r))*215;float*b=PX(X,Y);b[0]+=e;b[1]+=e;b[2]+=e*1.05f;}}
  if(birds)for(int k=0;k<birds;k++){float bx=-160+t*(46+4*rn(k,1,seed))+k*62-120*rn(k,2,seed)+120,by=hz-250+90*rn(k,3,seed)+18*sinf(t*.5f+k)-t*3,s=11+9*rn(k,4,seed),fl=sinf(t*(6+2*rn(k,5,seed))+k*2);
   for(int Y=by-s*1.3f;Y<=by+s*1.3f;Y++)for(int X=bx-s*1.6f;X<=bx+s*1.6f;X++){if(X<0||X>=W||Y<0||Y>=BH)continue;float u=fabsf(X-bx)/(s*1.4f);if(u>1)continue;float yw=by-fl*s*.55f*sinf(u*2.2f)+u*u*s*.35f;float a=cl(1.9f*(1-u*.75f)-fabsf(Y-yw)+.5f)*.85f;float*b=PX(X,Y);b[0]+=(nearc.r-b[0])*a;b[1]+=(nearc.g-b[1])*a;b[2]+=(nearc.b-b[2])*a;}}
  if(obj){float q=ss(0,pz+3,t);float s=os0+(os1-os0)*q,cx=ox0+(ox1-ox0)*q-(olay>=0?L[olay].par*t:0),by=oy+(bob?4*sinf(t*1.1f):0),tilt=bob?.035f*sinf(t*.9f+.6f):0;
   if(olay>=0){int ix=cx<0?0:cx>W-1?W-1:cx;by=hh[olay][ix]+oy;}
   int lv=0;while(lv<nm-1&&s*(1<<lv)<.5f)lv++;float ls=s*(1<<lv);float hw=sw[lv]*ls/2,ht=shh[lv]*ls;C sc=mk(nearc.r*.8f,nearc.g*.8f,nearc.b*.8f);float em=oemi*ss(1,1.6f,t)*(obj==5?.82f+.12f*sinf(t*11)+.08f*sinf(t*17.3f):1);
   for(int Y=by-ht-4;Y<=by+3;Y++)for(int X=cx-hw-14;X<=cx+hw+14;X++){if(X<0||X>=W||Y<0||Y>=BH)continue;float ry=by-Y,rx=X-cx;float u=(rx+tilt*ry)/ls+sw[lv]/2.f-.5f,v=shh[lv]-ry/ls-.5f;int i=floorf(u),j=floorf(v);if(i<0||j<0||i>=sw[lv]-1||j>=shh[lv]-1)continue;float a=u-i,e=v-j;unsigned char*g=sp[lv]+(j*sw[lv]+i)*2;int r=sw[lv]*2;
     #define SM(o) (((g[o]*(1-a)+g[2+o]*a)*(1-e)+(g[r+o]*(1-a)+g[r+2+o]*a)*e)/255)
     float m=SM(0),z=SM(1)*em;float*b=PX(X,Y);b[0]+=(sc.r-b[0])*m;b[1]+=(sc.g-b[1])*m;b[2]+=(sc.b-b[2])*m;b[0]+=(255-b[0])*z;b[1]+=(196-b[1])*z;b[2]+=(104-b[2])*z;}
   if(em>0){float lx=cx+lampx*s,ly=by-lampy*s;float R=obj==5?150:60;for(int Y=ly-R*3;Y<=ly+R*3;Y++)for(int X=lx-R*3;X<=lx+R*3;X++){if(X<0||X>=W||Y<0||Y>=BH)continue;float d=hypotf(X-lx,Y-ly);float e=em*(obj==5?.55f:.5f)*(expf(-d/(R*.5f))-.0025f);if(e<0)continue;float*b=PX(X,Y);b[0]+=e*165;b[1]+=e*96;b[2]+=e*32;}
    if(beam){float co=cosf(t*.9f+.3f),ac=fabsf(co);for(int Y=ly-170;Y<=ly+170;Y++)for(int X=0;X<W;X++){if(Y<0||Y>=BH)continue;float d=(X-lx)*(co>0?1:-1);if(d<0)continue;float wd=5+d*.085f;float e=em*.62f*(.15f+.85f*ac)*expf(-d/(90+620*ac))*expf(-(Y-ly)*(Y-ly)/(wd*wd))*ss(0,16,d);float*b=PX(X,Y);b[0]+=e*190;b[1]+=e*172;b[2]+=e*120;}}}}
  C deep=mk(nearc.r*.5f+mid.r*.35f,nearc.g*.5f+mid.g*.38f,nearc.b*.5f+mid.b*.42f);
  for(int y=0;y<H;y++){float dp=y-WL;
   for(int x=0;x<W;x++){float r,g,bl;
    if(y<BH){float*b=PX(x,y);r=b[0];g=b[1];bl=b[2];}
    else{float z=1+dp/75.f;
     float rp=sinf(dp*1.05f/sqrtf(z)-t*1.5f+3*n2(x/(90.f*z),dp/(9*z)+t*.35f,5))*.6f+(n2(x/(38.f*z)+t*.25f,dp/(4.f*z)-t*.6f,9)-.5f)*1.6f;
     float yy=WL-1-dp*.95f*(WL<1240?.8f:1)+rp*rip*(1.2f+dp*.035f),xx=x+rp*rip*(1+dp*.02f);
     int yi=yy<0?0:yy>WL-1?WL-1:yy,xi=xx<0?0:xx>W-1?W-1:xx;float*b=PX(xi,yi);float k=.16f+.34f*cl(dp/600);if(rip>1.5f)k+=.10f+.16f*ss(.2f,-1,rp);
     r=b[0]*.86f*(1-k)+deep.r*k;g=b[1]*.88f*(1-k)+deep.g*k;bl=b[2]*.94f*(1-k)+deep.b*k;
     if(stype){float up=ss(WL+20,WL-160,sy);float gl=up*sglow*expf(-fabsf(x-sx)/(34+dp*.16f))*ss(.35f,1.1f,rp)*(1-.5f*cl(dp/580));r+=gl*(stype==2?90:120);g+=gl*(stype==2?95:88);bl+=gl*(stype==2?105:48);}
     if(rip>1.5f){float cr=ss(.85f,1.25f,rp)*(.05f+.10f*cl(dp/400));r+=(hor.r-r)*cr;g+=(hor.g-g)*cr;bl+=(hor.b-bl)*cr;}}
    float vg=1-.25f*powf(fabsf(y-960)/960.f,3);r*=vg;g*=vg;bl*=vg;float n=rn(x+f*17,y,3)+rn(x,y+f*31,4)-1;r+=n;g+=n;bl+=n;unsigned char*o=O+(y*W+x)*3;
    o[0]=r<0?0:r>255?255:r+.5f;o[1]=g<0?0:g>255?255:g+.5f;o[2]=bl<0?0:bl>255?255:bl+.5f;}}
  // weather and drifting things, in front of the scene
  float pr=pr0+(pr1-pr0)*p;
  #define ADD(X,Y,R_,G_,B_,a_) {unsigned char*o=O+((Y)*W+(X))*3;float A_=(a_);o[0]+=(R_-o[0])*A_;o[1]+=(G_-o[1])*A_;o[2]+=(B_-o[2])*A_;}
  if(pt==1&&pr>.01f)for(int k=0;k<420;k++){float dz=.4f+.6f*rn(k,1,seed),sp_=1500*dz;float y=fmodf(rn(k,2,seed)*2100+t*sp_,2100)-120,x=rn(k,3,seed)*1200-60-y*.05f+30;float ln=60*dz;for(int j=0;j<ln;j++){int Y=y+j;float X=x-j*.05f;int i=floorf(X);float fr=X-i;if(Y<0||Y>=H||i<0||i>=W-1)continue;float a=.30f*pr*dz*sinf(3.14f*j/ln);ADD(i,Y,205,215,228,a*(1-fr));ADD(i+1,Y,205,215,228,a*fr);}}
  if((pt==2||pt==3||pt==5)&&pr>.01f){int N=pt==2?300:pt==3?46:34;for(int k=0;k<N;k++){float dz=rn(k,1,seed),x,y,r,a;float cr=245,cg=248,cb=255;
    if(pt==2){r=1.4f+3.6f*dz*dz;y=fmodf(rn(k,2,seed)*2000+t*(50+110*dz),2000)-40;x=rn(k,3,seed)*W+26*sinf(t*(.4f+.5f*dz)+k)-t*8;x=fmodf(x+2*W,W);a=.8f*pr*(.45f+.55f*dz);}
    else if(pt==3){r=3+4*dz;x=rn(k,2,seed)*W+60*sinf(t*(.25f+.3f*dz)+k*1.7f);y=1080+rn(k,3,seed)*720+40*sinf(t*(.35f+.3f*dz)+k);float b=sinf(t*(1.1f+dz)+k*2.3f);a=pr*ss(-.2f,.9f,b);cr=250;cg=232;cb=120;}
    else{r=6+7*dz;y=fmodf(rn(k,2,seed)*2000+t*(60+70*dz),2000)-40;x=fmodf(rn(k,3,seed)*W+45*sinf(t*.8f+k)+t*28+2*W,W);a=.85f*pr;cr=252;cg=190;cb=196;}
    int R=pt==3?r*6:pt==5?r+2:r*2+1;float ca=cosf(t*1.4f+k),sa=sinf(t*1.4f+k);
    for(int j=-R;j<=R;j++)for(int i=-R;i<=R;i++){int X=x+i,Y=y+j;if(X<0||X>=W||Y<0||Y>=H)continue;float ddx=X-x,ddy=Y-y,m;
     if(pt==5){float u=ddx*ca+ddy*sa,v=(-ddx*sa+ddy*ca)*2.1f;m=cl(r-hypotf(u,v)+.5f)*a;}
     else{float d2=(ddx*ddx+ddy*ddy)/(r*r);m=pt==3?a*(expf(-d2*2.2f)+.22f*expf(-sqrtf(d2)*.9f)*(1-cl(sqrtf(d2)/6))):a*expf(-d2*1.1f);}
     if(m>.004f)ADD(X,Y,cr,cg,cb,cl(m));}}}
  for(int i=0;i<nl;i++){float a=(ta[i]<=0?1:ss(ta[i],ta[i]+.5f,t))*(1-ss(tb[i]-.4f,tb[i],t));if(a<=0)continue;
   float rise=ta[i]<=0?0:18*(1-ss(ta[i],ta[i]+.8f,t));int ri=rise;float rf=rise-ri;
   for(int y=0;y<th[i]-1;y++){int Y=ty[i]+y+ri;if(Y<0||Y>=H)continue;for(int x=0;x<W;x++){int j=(y*W+x)*2,ju=y?j-2*W:j;
     float s=(tm[i][j+1]*(1-rf)+tm[i][ju+1]*rf)/255*a,m=(tm[i][j]*(1-rf)+tm[i][ju]*rf)/255*a;if(s+m<=.002f)continue;unsigned char*o=O+(Y*W+x)*3;
     for(int c=0;c<3;c++){float v=o[c];float sc=c==0?10:c==1?14:34;v+=(sc-v)*s*.68f;float wc=c==2?240:c==1?250:255;v+=(wc-v)*m;o[c]=v;}}}}
  fwrite(O,1,W*H*3,stdout);
 }
}
