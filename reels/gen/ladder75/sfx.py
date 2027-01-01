import numpy as np, wave
from scipy.signal import butter,sosfilt,fftconvolve
R=48000;N=int(17.4*R);rng=np.random.default_rng(75)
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

put(.55,whoosh(.32),.16,0,.3);put(.9,thud(1.1,58),.7,0,.35);put(.9,slap(),.6,0,.4)
for j,p in enumerate((783.99,1174.66)): put(.92+j*.06,bell(p,1.2),.07,0,.6)
put(1.55,whoosh(.3),.14,0,.3)
def reps(t0,per,bot,n=5,kind='squat'):
    for k in range(n):
        b=t0+per*k+bot
        if kind=='squat': put(b,thud(.9,52),.5,-.2,.2);put(b+.02,thud(.7,62),.35,.3,.2)
        if kind=='lunge': put(b,thud(1.0,54),.55,-.3,.22);put(b+.03,step(80),.3,.3,.2)
        if kind=='push': put(b,thud(.8,58),.5,-.25,.2);put(b+.03,slap(),.35,.3,.3)
        put(t0+per*(k+1),tick(1300+160*k),.16,(-.2 if k%2 else .2),.15);put(t0+per*(k+1)-.04,breath(.22),.10,0,.2)
    put(t0-.18,whoosh(.3),.16,rng.uniform(-.4,.4),.3)
reps(1.8,.48,.24,5,'squat')
reps(4.3,.52,.20,5,'lunge')
reps(6.8,.50,.25,5,'push')
for k in range(5):
    b=9.2+.48*k
    put(b+.19,step(64),.5,-.3,.2);put(b+.21,step(70),.4,.3,.2);put(b+.43,step(76),.5,-.2,.2);put(b+.45,step(82),.4,.2,.2);put(b+.1,whoosh(.18),.06,0,.2)
    put(b+.48,tick(1300+160*k),.16,(-.2 if k%2 else .2),.15)
put(9.02,whoosh(.3),.16,0,.3)
for k in range(5):
    b=11.6+.48*k
    put(b+.02,step(60),.3,0,.2);put(b+.24,whoosh(.16),.06,0,.2);put(b+.48,thud(.9,50),.55,-.2,.2);put(b+.5,thud(.7,58),.4,.3,.2);put(b+.48,tick(1300+160*k),.16,(-.2 if k%2 else .2),.15)
put(11.42,whoosh(.3),.16,0,.3)
# 몽타주: 컷마다 슬랩 + 오르는 음
for i,p in enumerate((659.25,830.6,1046.5)):
    b=14.0+.53*i;put(b-.04,whoosh(.16),.18,0,.3);put(b,slap(),.9,0,.35);put(b,thud(1.0,50+4*i),.6,0,.3);put(b+.01,bell(p,1.0),.10,0,.5)
put(15.08,bell(1318.5,1.6),.12,0,.5);put(15.1,bell(1568,1.8),.10,0,.5)
t=T(1.0);put(14.0,np.tanh(1.6*np.sin(2*np.pi*(45*t+6*(1-np.exp(-10*t)))))*np.exp(-t*3),.5,0,.3)
# 마무리
put(15.55,whoosh(.36,up=False),.2,0,.35);put(15.72,thud(.9,54),.4,0,.3)
for i in range(4): put(15.78+.13*i,tick(1150+170*i),.22,-.4,.35)
put(15.85,slap(),.8,0,.5);t=T(1.2);put(15.85,f(nz(1.2),500,9000)*np.exp(-t*5),.16,0,.7)
for j,p in enumerate((587.33,739.99,880,1174.66)): put(15.87+j*.055,bell(p,1.8),.08,(j-1.5)*.25,.7)
put(16.4,thud(.6,95),.35,0,.2)
for j,p in enumerate((880,1174.66)): put(16.42+j*.09,bell(p,1.2),.13,0,.5)
for b,p,pn in((10.6,3300,.7),(10.75,3500,.7),(14.6,3200,-.7),(16.8,3600,.75),(16.92,3400,.75)): put(b,chirp(p),.03,pn,.7)
t=T(1.7);ir=np.stack([nz(1.7),nz(1.7)],1)*np.exp(-t*4.2)[:,None];ir=np.stack([f(ir[:,c],250,6500) for c in(0,1)],1);ir/=np.sqrt((ir**2).sum(0))
m=dry+np.stack([fftconvolve(wet[:,c],ir[:,c])[:len(dry)] for c in(0,1)],1)
m=m[:N];m[-int(.35*R):]*=np.linspace(1,0,int(.35*R))[:,None]
m=np.tanh(m*1.15);m/=abs(m).max()/.9
w=wave.open('sfx.wav','wb');w.setnchannels(2);w.setsampwidth(2);w.setframerate(R);w.writeframes((m*32767).astype('<i2').tobytes());w.close()
for a in np.arange(0,17.4,.5): 
    s=m[int(a*R):int((a+.5)*R)];print(f'{a:.1f}:{20*np.log10(np.sqrt((s**2).mean())+1e-6):.0f}',end=' ')
