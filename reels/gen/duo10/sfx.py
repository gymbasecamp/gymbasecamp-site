import numpy as np, wave
from scipy.signal import butter,sosfilt,fftconvolve
R=48000;N=int(16.6*R);rng=np.random.default_rng(101)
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

L=np.resize(nz(20),len(dry));Rr=np.resize(nz(20),len(dry));tt=np.arange(len(dry))/R
for c,x in((0,L),(1,Rr)): dry[:,c]+=f(x,120,520)*.020*(1+.5*np.sin(tt*1.1+c))
def slap(g=1,pan=0): 
    return clap()*g
def step(p=70): return thud(.55,p)
def chirp(p):
    t=T(.09);return np.sin(2*np.pi*(p*t+ (900/38)*np.sin(38*t)))*np.sin(np.pi*t/.09)**2
# 제목: 주먹 인사
put(.62,whoosh(.32),.16,0,.3);put(.95,thud(1.1,58),.75,0,.35);put(.95,slap(),.7,0,.4)
for j,p in enumerate((783.99,1174.66)): put(.96+j*.06,bell(p,1.2),.07,0,.6)
# 초시계 (뒤로 갈수록 빨라짐)
a=2.2
while a<11.9:
    q=(a-2.2)/9.8;put(a,tick(1250+650*q),.085+.10*q**2,(-.15 if int(a*10)%2 else .15),.12);a+=.35-.235*q
for c in(2.2,4.3,6.4,8.2,10.1): put(c-.20,whoosh(.34),.17,rng.uniform(-.4,.4),.3)
# 스쿼트: 일어날 때 손뼉
for k in range(3): 
    b=2.24+.70*k;put(b,slap(),1.0,0,.4)
    put(b+.31,thud(.9,52),.5,-.2,.2);put(b+.32,thud(.7,62),.3,.3,.2);put(b+.45,breath(),.12,0,.2)
# 푸시업: 바닥 → 손바닥 터치
for b in(4.54,5.59): put(b,thud(.8,58),.55,-.25,.2);put(b+.03,thud(.7,66),.4,.3,.2);put(b+.18,breath(.24),.14,0,.2)
for b in(5.04,6.09): put(b,slap(),.95,0,.4)
# 런지: 발 딛는 소리
for b in(6.72,7.62): put(b,thud(1.0,54),.62,-.35,.22);put(b+.03,thud(.8,60),.45,.35,.22);put(b+.15,breath(),.12,0,.2)
for b in(7.18,8.05): put(b,step(76),.35,-.2,.2);put(b+.03,step(82),.3,.25,.2)
# 점핑잭
for k in range(3):
    b=8.2+.267+.633*k;put(b,step(64),.55,-.3,.2);put(b+.02,step(70),.45,.3,.2);put(b,whoosh(.18),.06,0,.2)
    if b+.316<10.1: put(b+.316,step(74),.5,-.2,.2);put(b+.33,step(80),.4,.2,.2)
# 등 대고 버티기: 심장 소리가 빨라지고 음이 올라감
a=10.2
while a<11.95:
    q=(a-10.1)/1.9;put(a,thud(.9,46),.5+.25*q,0,.15);put(a+.11,thud(.7,50),.3+.2*q,0,.15);a+=.44-.2*q
for b in(10.5,11.1,11.6): put(b,breath(.3),.17,rng.uniform(-.4,.4),.2)
t=T(1.9);u=t/1.9;ph=2*np.pi*np.cumsum(98*2**(u*1.9))/R
put(10.2,(np.tanh(np.sin(ph)+.5*np.sin(2.005*ph))*.3+f(nz(1.9),1500,8000)*.3)*u**3,.30,0,.3)
# 0:00 → 점프 하이파이브
put(12.0,bell(1046.5,1.0),.14,0,.5);put(12.05,whoosh(.34),.3,0,.3)
H=12.41
t=T(1.8);put(H,np.tanh(2.2*np.sin(2*np.pi*(38*t+4*(1-np.exp(-16*t)))))*np.exp(-t*2.8),.75,0,.25)
put(H,slap(),1.5,0,.7);put(H,thud(1.5,50),.8,0,.5);t=T(1.4);put(H,f(nz(1.4),400,8000)*np.exp(-t*4.8),.18,0,.7)
for j,p in enumerate((587.33,739.99,880,1174.66,1479.98)): put(H+.02+j*.055,bell(p,2.0),.085,(j-2)*.25,.7)
# 마지막 요약
put(13.34,whoosh(.36,up=False),.2,0,.35);put(13.52,thud(.9,54),.4,0,.3)
for i in range(4): put(13.55+.13*i,tick(1150+170*i),.22,-.4,.35)
put(14.47,thud(.6,95),.35,0,.2)
for j,p in enumerate((880,1174.66)): put(14.48+j*.09,bell(p,1.2),.13,0,.5)
for b,p,pn in((8.9,3300,.7),(9.05,3500,.7),(13.9,3200,-.7),(14.02,3450,-.7),(14.14,3300,-.7),(15.3,3600,.75),(15.42,3400,.75),(15.9,3300,-.6),(16.0,3550,-.6)): put(b,chirp(p),.035,pn,.7)
for k in range(3): put(14.0+.95*k,breath(.4),.10,-.3,.2)
t=T(1.7);ir=np.stack([nz(1.7),nz(1.7)],1)*np.exp(-t*4.2)[:,None];ir=np.stack([f(ir[:,c],250,6500) for c in(0,1)],1);ir/=np.sqrt((ir**2).sum(0))
m=dry+np.stack([fftconvolve(wet[:,c],ir[:,c])[:len(dry)] for c in(0,1)],1)
m=m[:N];m[-int(.35*R):]*=np.linspace(1,0,int(.35*R))[:,None]
m=np.tanh(m*1.15);m/=abs(m).max()/.9
w=wave.open('sfx.wav','wb');w.setnchannels(2);w.setsampwidth(2);w.setframerate(R);w.writeframes((m*32767).astype('<i2').tobytes());w.close()
for a in np.arange(0,16.6,.5): 
    s=m[int(a*R):int((a+.5)*R)];print(f'{a:.1f}:{20*np.log10(np.sqrt((s**2).mean())+1e-6):.0f}',end=' ')
