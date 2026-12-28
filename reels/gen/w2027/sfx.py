import numpy as np, wave
from scipy.signal import butter,sosfilt,fftconvolve
R=48000;N=int(17.3*R);rng=np.random.default_rng(2027)
dry=np.zeros((N+R*3,2));wet=np.zeros((N+R*3,2))
def f(x,lo=None,hi=None,o=2):
    if lo: x=sosfilt(butter(o,lo,'high',fs=R,output='sos'),x)
    if hi: x=sosfilt(butter(o,hi,'low',fs=R,output='sos'),x)
    return x
def T(d): return np.arange(int(d*R))/R
def nz(d): return rng.standard_normal(int(d*R))
def put(t,x,g=1,pan=0,rv=.15):
    i=int(max(t,0)*R);a=(pan+1)*np.pi/4;s=np.stack([x*np.cos(a),x*np.sin(a)],1)*g*1.3
    e=min(i+len(s),len(dry));dry[i:e]+=s[:e-i];wet[i:e]+=s[:e-i]*rv
def tick(p): t=T(.035);return np.sin(2*np.pi*p*t)*np.exp(-t*170)+.5*f(nz(.035),3000)*np.exp(-t*400)
def thud(w=1,p=52):
    t=T(.42);ph=2*np.pi*(p*t+(75/28)*(1-np.exp(-28*t)))
    return np.tanh(1.6*np.sin(ph)*np.exp(-t*(9/w)))+.55*np.sin(3*ph)*np.exp(-t*20)+.3*np.sin(5*ph)*np.exp(-t*30)+.8*f(nz(.42),200,2200)*np.exp(-t*48)+.18*f(nz(.42),2500,9000)*np.exp(-t*90)
def whoosh(d,c=1200,up=True):
    t=T(d);u=t/d;x=nz(d);a=f(x,200,900);b=f(x,900,5500);m=u if up else 1-u;return (a*(1-m)*1.6+b*m*1.5)*(np.sin(np.pi*u**(1.7 if up else .6))**2)
def clap():
    t=T(.16);e=sum(np.where(t>=o,np.exp(-(t-o)*k),0)*g for o,k,g in((0,300,.6),(.009,320,.7),(.019,60,1)));return f(nz(.16),750,6500)*e
def breath(d=.26): t=T(d)/d;return f(nz(d),900,4200)*np.sin(np.pi*t**.6)**2
def bell(p,d=1.4): t=T(d);return sum(a*np.sin(2*np.pi*p*m*t)*np.exp(-t*k) for m,a,k in((1,1,3),(2.76,.45,5),(5.4,.25,9),(8.9,.12,14)))
def snow(d=.5): t=T(d);return f(nz(d),2200,9500)*np.exp(-t*8)*(1-np.exp(-t*150))
# 바람(잔잔한 바닥음)
L=nz(20)[:len(dry)];Rr=nz(20)[:len(dry)]
L=np.resize(L,len(dry));Rr=np.resize(Rr,len(dry));tt=np.arange(len(dry))/R
for c,x in((0,L),(1,Rr)): dry[:,c]+=f(x,120,520)*.022*(1+.5*np.sin(tt*1.1+c))
# 카운트 소리: 숫자 증가 속도에 맞춤
def ticks(t0,t1,fn,step,p0,p1,g):
    ts=np.arange(t0,t1,1/960);v=np.array([fn(a) for a in ts]);last=-1;lt=-9
    for a,x in zip(ts,v):
        k=int(x//step)
        if k!=last and a-lt>.028: put(a,tick(p0+(p1-p0)*x/2027),g,rng.uniform(-.25,.25),.1);last=k;lt=a
eo=lambda q:1-(1-np.clip(q,0,1))**3
ticks(0.05,1.22,lambda a:2027*eo((a-.05)/1.15),45,900,1700,.20)
put(1.2,thud(1.5,46),.62,0,.35);put(1.2,bell(880,1.0),.05,0,.6)
for i,(a,b,n0,n1) in enumerate([(2.1,4.1,0,800),(4.1,5.8,800,1200),(5.8,7.5,1200,1600),(7.5,9.2,1600,1827)]): ticks(a,b,lambda x:n0+(n1-n0)*(x-a)/(b-a),16 if i==0 else 10,900,1700,.075)
for c in(2.1,4.1,5.8,7.5,9.2): put(c-.20,whoosh(.34),.17,rng.uniform(-.4,.4),.3)
for k in range(3): # 스쿼트
    b=2.1+.19+.62*k;put(b-.02,thud(1.1,50),.72,0,.22);put(b+.03,thud(.7,62),.25,.5,.2);put(b+.06,thud(.7,58),.22,-.5,.2);put(b+.16,breath(),.13,-.1,.2)
for k in range(3): # 푸시업
    b=4.1+.18+.56*k;put(b-.02,thud(.8,58),.62,.1,.2);put(b+.12,breath(.22),.15,.1,.2)
    b=4.1+.46+.56*k
    if b<5.75: put(b,thud(.6,68),.3,.55,.25)
for k in range(2): # 싯업: 손뼉 + 등 닿는 소리
    put(5.8+.245+.85*k,clap(),1.0,0,.45);put(5.8+.67+.85*k,thud(.6,64),.42,-.35,.2);put(5.8+.69+.85*k,thud(.6,70),.36,.35,.2)
for k in range(2): # 로잉: 당기고 풀리는 팬 바람
    s=7.5+.0+.835*k;d=.80;t=T(d);x=nz(d);e=np.minimum(t/.2,1)**1.5*np.exp(-np.maximum(t-.22,0)*3.2);fl=1+.5*np.sin(2*np.pi*(26*t-5*t*t))
    put(s,f(x,350,3000)*e*fl,.26,.3,.15);put(s,thud(.6,72),.35,0,.15)
    for j in range(9): put(s+.03+j*.022,tick(2600),.05,.2,.05)
    put(s+.42,breath(.24),.12,-.2,.2)
# 버피 → 2027
for l,g,p in((.21,.45,62),(.37,.4,58),(.53,.62,54),(.84,.5,60)): put(9.2+l,thud(.8,p),g,0,.2)
ticks(9.2,10.5,lambda a:1827+200*(lambda q:q*q*(3-2*q))(np.clip((a-9.2)/1.28,0,1)),5,900,1900,.10)
t=T(1.33);u=t/1.33;ph=2*np.pi*np.cumsum(110*2**(u*2.3))/R
put(9.2,(np.tanh(np.sin(ph)+.5*np.sin(2.005*ph)+.3*np.sin(3.01*ph))*.35+f(nz(1.33),1500,9000)*.35)*u**2.6,.36,0,.3)
put(10.18,whoosh(.3),.3,0,.3);put(10.2,snow(.6),.35,0,.3)
H=10.55
t=T(1.8);put(H,np.tanh(2.2*np.sin(2*np.pi*(38*t+4*(1-np.exp(-16*t)))))*np.exp(-t*2.6),.85,0,.25)
put(H,thud(1.6,48),.9,0,.6);t=T(1.6);put(H,f(nz(1.6),300,8000)*np.exp(-t*4.2),.24,0,.7)
for j,p in enumerate((523.25,659.25,783.99,1046.5,1318.5)): put(H+.02+j*.055,bell(p,2.0),.085,(j-2)*.25,.7)
for _ in range(620): # 박수
    a=H+.12+rng.random()**1.0*2.55;env=min((a-H)/.35,1)*min((13.35-a)/.7,1)
    if env>0: put(a,clap()*rng.uniform(.5,1),.085*env,rng.uniform(-.95,.95),.5)
for a in np.arange(11.3,13.2,.5236): put(a+.12,thud(.6,64),.28,rng.uniform(-.3,.3),.25)
for _ in range(26): put(rng.uniform(H+.2,13.1),bell(rng.choice([2093,2637,3136,3951]),.6),.018,rng.uniform(-.8,.8),.8)
# 마지막: 혼자 227
put(13.14,whoosh(.36,up=False),.2,0,.35);put(13.32,thud(1.1,50),.5,0,.35)
for k in range(4):
    b=13.3+.425+1.05*k
    if b<17: put(b,thud(.7,56),.34,.45,.2)
for i in range(4): put(13.3+.27+.14*i,tick(1150+170*i),.28,-.4,.35)
put(14.46,thud(.6,95),.35,0,.2)
for j,p in enumerate((783.99,1046.5)): put(14.47+j*.09,bell(p,1.2),.13,0,.5)
t=T(1.7);ir=np.stack([nz(1.7),nz(1.7)],1)*np.exp(-t*4.2)[:,None];ir=np.stack([f(ir[:,c],250,6500) for c in(0,1)],1);ir/=np.sqrt((ir**2).sum(0))
m=dry+np.stack([fftconvolve(wet[:,c],ir[:,c])[:len(dry)] for c in(0,1)],1)
m=m[:N];m[-int(.35*R):]*=np.linspace(1,0,int(.35*R))[:,None]
m=np.tanh(m*1.15);m/=abs(m).max()/.9
w=wave.open('sfx.wav','wb');w.setnchannels(2);w.setsampwidth(2);w.setframerate(R);w.writeframes((m*32767).astype('<i2').tobytes());w.close()
for a in np.arange(0,17.3,.5): 
    s=m[int(a*R):int((a+.5)*R)];print(f'{a:.1f}:{20*np.log10(np.sqrt((s**2).mean())+1e-6):.0f}',end=' ')
