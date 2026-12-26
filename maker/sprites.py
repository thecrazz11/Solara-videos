import math,random
from PIL import Image,ImageDraw,ImageFilter
S=3
def new(w,h):
    a=Image.new("L",(w*S,h*S));b=Image.new("L",(w*S,h*S));return a,b,ImageDraw.Draw(a),ImageDraw.Draw(b)
def fin(a,b,w,h): return a.resize((w,h),Image.LANCZOS),b.resize((w,h),Image.LANCZOS)
def sc(p): return [(x*S,y*S) for x,y in p]
def tree(seed=3):
    w,h=800,600;a,b,d,e=new(w,h);r=random.Random(seed)
    def br(x,y,ang,ln,wd,n):
        x2,y2=x+ln*math.cos(ang),y-ln*math.sin(ang)
        px,py=math.sin(ang),math.cos(ang);w2=wd*.68
        d.polygon(sc([(x-px*wd/2,y-py*wd/2),(x+px*wd/2,y+py*wd/2),(x2+px*w2/2,y2+py*w2/2),(x2-px*w2/2,y2-py*w2/2)]),fill=255)
        d.ellipse([(x2-w2/2)*S,(y2-w2/2)*S,(x2+w2/2)*S,(y2+w2/2)*S],fill=255)
        if n<=3:
            for _ in range(7):
                q=r.uniform(5,15);cx,cy=x2+r.gauss(0,17),y2+r.gauss(0,14);d.ellipse([(cx-q)*S,(cy-q*.8)*S,(cx+q)*S,(cy+q*.8)*S],fill=255)
        if n==0:return
        for s in ((-1,1) if n<6 else (-1,1,.1)):
            br(x2,y2,ang+s*r.uniform(.28,.55),ln*r.uniform(.72,.86),w2,n-1)
    br(400,598,math.pi/2+.04,118,30,6)
    return (*fin(a,b,w,h),0,0)
def lighthouse():
    w,h=260,400;a,b,d,e=new(w,h);c=110
    d.polygon(sc([(0,400),(20,372),(62,352),(100,346),(170,350),(214,370),(260,400)]),fill=255)
    d.polygon(sc([(c-26,352),(c+26,352),(c+16,118),(c-16,118)]),fill=255)
    d.rectangle([(c-24)*S,110*S,(c+24)*S,119*S],fill=255);d.rectangle([(c-14)*S,84*S,(c+14)*S,112*S],fill=255)
    d.polygon(sc([(c-19,85),(c+19,85),(c,62)]),fill=255);d.rectangle([(c-1.5)*S,48*S,(c+1.5)*S,66*S],fill=255)
    d.rectangle([150*S,322*S,200*S,358*S],fill=255);d.polygon(sc([(144,324),(206,324),(175,302)]),fill=255)
    e.rectangle([(c-9)*S,89*S,(c+9)*S,107*S],fill=255);e.rectangle([168*S,332*S,179*S,344*S],fill=255)
    return (*fin(a,b,w,h),c-130,400-98)
def boat():
    w,h=240,270;a,b,d,e=new(w,h)
    d.polygon(sc([(30,232),(212,226),(188,262),(56,264)]),fill=255);d.rectangle([117*S,14*S,121*S,232*S],fill=255)
    d.polygon(sc([(124,20),(126,214),(204,212),(176,150),(146,80)]),fill=235);d.polygon(sc([(114,40),(112,214),(44,218),(74,140)]),fill=205)
    return (*fin(a,b,w,h),0,0)
def camp():
    w,h=420,190;a,b,d,e=new(w,h)
    d.polygon(sc([(20,190),(118,52),(216,190)]),fill=255);d.line(sc([(118,52),(108,38)]),fill=255,width=4*S);d.line(sc([(118,52),(128,38)]),fill=255,width=4*S)
    e.polygon(sc([(92,190),(118,92),(144,190)]),fill=95)
    d.line(sc([(296,188),(352,176)]),fill=255,width=9*S);d.line(sc([(300,176),(352,188)]),fill=255,width=9*S)
    e.polygon(sc([(306,180),(302,158),(314,146),(320,120),(332,142),(342,152),(342,180)]),fill=255)
    d.ellipse([372*S,132*S,388*S,148*S],fill=255);d.polygon(sc([(366,190),(368,152),(392,152),(402,190)]),fill=255)
    return (*fin(a,b,w,h),325-210,190-158)
def cabin():
    w,h=150,130;a,b,d,e=new(w,h)
    d.rectangle([28*S,66*S,122*S,130*S],fill=255);d.polygon(sc([(14,70),(136,70),(75,22)]),fill=255);d.rectangle([98*S,20*S,110*S,56*S],fill=255)
    e.rectangle([44*S,80*S,64*S,100*S],fill=255);e.rectangle([86*S,80*S,106*S,100*S],fill=255)
    return (*fin(a,b,w,h),-21,40)
make={1:cabin,2:tree,3:lighthouse,4:boat,5:camp}
