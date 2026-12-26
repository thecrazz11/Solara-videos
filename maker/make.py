import json,sys,struct,subprocess,os,numpy as np
from PIL import Image,ImageDraw,ImageFont,ImageFilter
from scipy.signal import fftconvolve
from scipy.io import wavfile
cfg=json.load(open(sys.argv[1]));mode=sys.argv[2]
font=subprocess.check_output(["fc-match","-f","%{file}","Crimson Text:semibold"],text=True)
F=ImageFont.truetype(font,124);LH=132
with open("text.raw","wb") as f:
    f.write(struct.pack("i",len(cfg["lines"])))
    for a,b,txt in cfg["lines"]:
        rows=txt.split("\n");h=LH*len(rows)+120
        m=Image.new("L",(1080,h));d=ImageDraw.Draw(m)
        for i,r in enumerate(rows):
            assert d.textlength(r,font=F)<900,r
            d.text((540,60+LH*i+LH/2),r,font=F,fill=255,anchor="mm")
        s=m.filter(ImageFilter.GaussianBlur(16)).point(lambda v:min(255,int(v*1.5)))
        f.write(struct.pack("iiff",620-h//2,h,a,b)+np.dstack([m,s]).tobytes())
subprocess.check_call("gcc -O3 -march=native -ffast-math -o scene scene.c -lm -w",shell=True)
D=cfg["duration"];N=int(D*30);S=str(cfg["seed"])
def run(a,b,out,still=False):
    enc=["-frames:v","1"] if still else "-c:v libx264 -crf 17 -preset veryfast -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf scale=out_color_matrix=bt709".split()
    p=subprocess.Popen(["./scene",str(a),str(b),S,"text.raw"],stdout=subprocess.PIPE)
    return subprocess.Popen(["ffmpeg","-v","error","-y","-f","rawvideo","-pix_fmt","rgb24","-s","1080x1920","-r","30","-i","-",*enc,out],stdin=p.stdout)
if mode=="stills":
    for t in map(float,sys.argv[3:]): assert run(int(t*30),int(t*30)+1,f"s_{t}.png",True).wait()==0
    ims=[Image.open(f"s_{float(t)}.png").resize((540,960)) for t in sys.argv[3:]]
    o=Image.new("RGB",(540*len(ims),960));[o.paste(i,(540*k,0)) for k,i in enumerate(ims)];o.save("sheet.png");sys.exit()
# music: soft pad and sparse bell notes, all synthesised here
sr=48000;n=int(D*sr);t=np.arange(n)/sr;L=np.zeros(n);R=np.zeros(n);rng=np.random.default_rng(cfg["seed"])
hz=lambda m:440*2**((m-69)/12)
ch=[[45,57,60,64,71],[41,53,60,64,69],[48,55,60,64,67],[43,55,59,62,69]];ch=[ch[0],ch[1],ch[2],ch[3],ch[1],ch[2]]
for i,c in enumerate(ch):
    st=i*4;env=np.clip((t-st+1)/2.2,0,1)*np.clip((st+5.2-t)/2,0,1);env=env*env*(3-2*env)
    for m in c:
        for k,det in enumerate((-.0018,.0018)):
            x=sum(np.sin(2*np.pi*hz(m)*(1+det)*h*t+rng.random()*6)/h**2.2 for h in (1,2,3,4))*env*.05*(1.4 if m<50 else 1)
            L+=x*(1 if k else .55);R+=x*(.55 if k else 1)
    for q,j in enumerate([2,4,3,1]):
        s0=int((st+q+.02)*sr)
        if s0>=n or (i==5 and q>1):continue
        u=t[:min(n-s0,int(3*sr))];f=hz(c[j]+12);note=(np.sin(2*np.pi*f*u)+.35*np.sin(4*np.pi*f*u)*np.exp(-u*3)+.12*np.sin(6*np.pi*f*u)*np.exp(-u*6))*np.exp(-u*1.7)*np.clip(u/.008,0,1)*(.09+.05*(i>=4))
        pan=.35+.3*rng.random();L[s0:s0+len(u)]+=note*(1-pan);R[s0:s0+len(u)]+=note*pan
u=np.arange(int(2.6*sr))/sr;out=[]
for x in (L,R):
    ir=rng.standard_normal(len(u))*np.exp(-u*2.4);ir=np.convolve(ir,np.ones(10)/10,"same");ir/=np.sqrt((ir**2).sum());out.append(x+.38*fftconvolve(x,ir)[:n])
a=np.stack(out,1);a*=(np.clip(t/.25,0,1)*np.clip((D-t)/1.5,0,1))[:,None];a*=.7/abs(a).max()
wavfile.write("m.wav",sr,(a*32767).astype(np.int16))
h=N//2;ps=[run(0,h,"a.mp4"),run(h,N,"b.mp4")];assert all(p.wait()==0 for p in ps)
open("l.txt","w").write("file a.mp4\nfile b.mp4\n")
subprocess.check_call(["ffmpeg","-v","error","-y","-f","concat","-i","l.txt","-i","m.wav","-c:v","copy","-af","loudnorm=I=-16:TP=-1.5","-ar","48000","-c:a","aac","-b:a","192k","-movflags","+faststart","-shortest","tmp.mp4"]);os.rename("tmp.mp4",cfg["out"])
