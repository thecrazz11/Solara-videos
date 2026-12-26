import sys,os,struct,subprocess,json,numpy as np
from PIL import Image,ImageDraw,ImageFont,ImageFilter
from scipy.signal import fftconvolve
from scipy.io import wavfile
import sprites
from batch import P,VIDS
font=subprocess.check_output(["fc-match","-f","%{file}","Crimson Text:semibold"],text=True)
F=ImageFont.truetype(font,124);LH=132
def timing(v):
    out=[];t=0
    for i,l in enumerate(v["lines"]):
        d=max(2.5,1.75+.068*len(l))+(.5 if i==0 else 0);last=i==len(v["lines"])-1
        out.append((t,t+d if not last else 999));t+=d+.15
    return out,round(t+1.1,1)
def prep(v,d):
    os.makedirs(d,exist_ok=True);T,D=timing(v)
    with open(d+"/text.raw","wb") as f:
        f.write(struct.pack("i",len(T)))
        for (a,b),txt in zip(T,v["lines"]):
            rows=txt.split("\n");h=LH*len(rows)+120;m=Image.new("L",(1080,h));dr=ImageDraw.Draw(m)
            for i,r in enumerate(rows):
                assert dr.textlength(r,font=F)<930,r
                dr.text((540,60+LH*i+LH/2),r,font=F,fill=255,anchor="mm")
            s=m.filter(ImageFilter.GaussianBlur(17)).point(lambda q:min(255,int(q*1.6)))
            f.write(struct.pack("iiff",620-h//2,h,a,b)+np.dstack([m,s]).tobytes())
    lx=ly=0
    if v["obj"]:
        r=sprites.make[v["obj"]]();a,e,lx,ly=r;lv=[]
        while len(lv)<5 and min(a.size)>8: lv.append((a,e));a=a.resize((a.width//2,a.height//2),Image.BOX);e=e.resize(a.size,Image.BOX)
        with open(d+"/sprite.raw","wb") as f:
            f.write(struct.pack("i",len(lv)))
            for a,e in lv:f.write(struct.pack("ii",*a.size)+np.dstack([a,e]).tobytes())
    q=[v["id"]*131,D*.12,D*.86]+[c for k in(v["a"],v["b"]) for col in P[k] for c in col]
    q+=[v["hz"],*v["cel"],*v["stars"],*v["cloud"],v["aur"],v["water"],v["rip"],len(v["layers"])]
    for l in v["layers"]:q+=l
    q+=[v["pt"],*v["pr"],v["birds"],v["obj"],v["olay"],*v["x"],v["y"],*v["s"],v["emi"],v["bob"],lx,ly,v["beam"]]
    np.array(q,np.float32).tofile(d+"/p.bin");return D
def run(d,a,b,out,still=False):
    enc=["-frames:v","1"] if still else "-c:v libx264 -crf 18 -preset veryfast -threads 1 -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -vf scale=out_color_matrix=bt709".split()
    p=subprocess.Popen(["./world",str(a),str(b),d+"/p.bin",d+"/text.raw",d+"/sprite.raw"],stdout=subprocess.PIPE)
    r=subprocess.run(["ffmpeg","-v","error","-y","-f","rawvideo","-pix_fmt","rgb24","-s","1080x1920","-r","30","-i","-",*enc,out],stdin=p.stdout);p.wait();assert r.returncode==0 and p.returncode==0,(d,p.returncode)
CH=[[[45,57,60,64,71],[41,53,60,64,69],[48,55,60,64,67],[43,55,59,62,69]],
[[48,55,60,64,71],[45,57,60,64,67],[41,53,57,60,67],[43,55,60,62,67]],
[[50,57,62,65,69],[46,58,62,65,69],[41,53,60,65,69],[48,55,60,64,67]],
[[43,55,59,62,66],[40,52,59,62,67],[48,55,59,64,67],[50,57,62,66,69]]]
ARP=[[2,4,3,1],[1,2,4,3],[4,3,2,1],[1,3,2,4]]
def music(v,D,out):
    sr=48000;n=int(D*sr);t=np.arange(n)/sr;L=np.zeros(n);R=np.zeros(n);rng=np.random.default_rng(v["id"]);tr=int(rng.integers(-2,3))
    hz=lambda m:440*2**((m+tr-69)/12);bar=3.6+.2*(v["id"]%4);nb=int(np.ceil(D/bar));ch=CH[v["tune"]]
    for i in range(nb):
        c=ch[i%4] if i<nb-1 else ch[0 if v["tune"]!=0 else 2];st=i*bar;env=np.clip((t-st+1)/2.2,0,1)*np.clip((st+bar+1.2-t)/2,0,1);env=env*env*(3-2*env)
        for m in c:
            for k,det in enumerate((-.0018,.0018)):
                x=sum(np.sin(2*np.pi*hz(m)*(1+det)*h*t+rng.random()*6)/h**2.2 for h in(1,2,3,4))*env*.05*(1.4 if m<50 else 1);L+=x*(1 if k else .55);R+=x*(.55 if k else 1)
        for q,j in enumerate(ARP[(v["tune"]+i//2)%4]):
            s0=int((st+q*bar/4+.02)*sr)
            if s0>=n-sr*1.2:continue
            u=t[:min(n-s0,int(3*sr))];f=hz(c[j]+12);w=(np.sin(2*np.pi*f*u)+.35*np.sin(4*np.pi*f*u)*np.exp(-u*3)+.12*np.sin(6*np.pi*f*u)*np.exp(-u*6))*np.exp(-u*1.7)*np.clip(u/.008,0,1)*(.09+.05*i/nb);pan=.35+.3*rng.random();L[s0:s0+len(u)]+=w*(1-pan);R[s0:s0+len(u)]+=w*pan
    u=np.arange(int(2.6*sr))/sr;o=[]
    for x in(L,R):
        ir=rng.standard_normal(len(u))*np.exp(-u*2.4);ir=np.convolve(ir,np.ones(10)/10,"same");ir/=np.sqrt((ir**2).sum());o.append(x+.38*fftconvolve(x,ir)[:n])
    a=np.stack(o,1);a*=(np.clip(t/.25,0,1)*np.clip((D-t)/1.4,0,1))[:,None];a*=.7/abs(a).max();wavfile.write(out,sr,(a*32767).astype(np.int16))
def name(v):return f"{v['id']:03d}-{v['slug']}.mp4"
if __name__=="__main__":
    from multiprocessing import Pool
    ids=[int(x) for x in sys.argv[2:]] or [v["id"] for v in VIDS];vs=[v for v in VIDS if v["id"] in ids]
    def still(v):
        d=f"t/{v['id']}";D=prep(v,d);T,_=timing(v)
        for k,tt in enumerate((T[1][0]+1.2,D-.7)):run(d,int(tt*30),int(tt*30)+1,f"{d}/s{k}.png",True)
    def full(v):
        d=f"t/{v['id']}";D=prep(v,d);run(d,0,int(D*30),d+"/v.mp4");music(v,D,d+"/m.wav");os.makedirs("out",exist_ok=True)
        subprocess.check_call(["ffmpeg","-v","error","-y","-i",d+"/v.mp4","-i",d+"/m.wav","-map","0:v","-map","1:a","-c:v","copy","-af","loudnorm=I=-16:TP=-1.5","-ar","48000","-c:a","aac","-b:a","192k","-shortest","-movflags","+faststart",d+"/f.mp4"]);os.rename(d+"/f.mp4","out/"+name(v));print(name(v),D,flush=True)
    import multiprocessing as mp;mp.set_start_method("fork",force=True)
    fn=still if sys.argv[1]=="stills" else full
    globals()["_f"]=fn
    ps=[]
    for v in vs:
        while len([p for p in ps if p.is_alive()])>=2:__import__("time").sleep(.05)
        p=mp.Process(target=fn,args=(v,));p.start();ps.append(p)
    [p.join() for p in ps];assert all(p.exitcode==0 for p in ps),[(v["id"],p.exitcode) for v,p in zip(vs,ps)]
    if sys.argv[1]=="stills":
        for part in range(0,len(vs),6):
            q=vs[part:part+6];o=Image.new("RGB",(360*len(q),1280))
            for i,v in enumerate(q):
                for k in(0,1):o.paste(Image.open(f"t/{v['id']}/s{k}.png").resize((360,640)),(360*i,640*k))
            o.save(f"sheet{part//6}.png")
