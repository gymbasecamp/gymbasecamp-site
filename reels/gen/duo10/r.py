import ctypes,numpy as np,cv2,sys,time,os
from PIL import Image,ImageDraw,ImageFont
G='/home/claude/gymbasecamp-site/reels/gen/fonts/'
L=ctypes.CDLL('/home/claude/duo/k.lib')
b=Image.new('L',(1024,512));q=ImageDraw.Draw(b);f=ImageFont.truetype(G+'BigShoulders-Bold.ttf',330);q.text((512,170),'GB',font=f,fill=255,anchor='mm');f=ImageFont.truetype(G+'BigShoulders-Bold.ttf',150);q.text((512,405),'BASECAMP',font=f,fill=255,anchor='mm')
L.setatl(1,np.asarray(b,np.uint8).tobytes())
CF=ImageFont.truetype(G+'BigShoulders-Bold.ttf',400)
T0,T1=2.2,12.0
def left(t): return 600 if t<T0 else 0 if t>=T1 else int(np.ceil(600*(1-(t-T0)/(T1-T0))))
def clk(t):
    s=left(t);m=Image.new('L',(1080,1920));d=ImageDraw.Draw(m)
    tx=f'{s//60:02d}:{s%60:02d}'
    w=[190]*2+[90]+[190]*2;x=540-sum(w)/2
    for c,a in zip(tx,w):
        d.text((x+a/2,470),c,font=CF,fill=255,anchor='mm');x+=a
    return m
def fr(t,w=1080,h=1920):
    L.setclk(np.asarray(clk(t),np.uint8).tobytes())
    o=np.empty((h,w,3),np.uint8);L.render(ctypes.c_float(t),w,h,o.ctypes.data_as(ctypes.c_void_p));return o
if __name__=='__main__':
    if sys.argv[1]=='s':
        s=float(sys.argv[2]);I=[]
        for t in sys.argv[4:]:
            a=time.time();I.append(fr(float(t),int(1080*s)//4*4,int(1920*s)//4*4));print(t,round(time.time()-a,2))
        cv2.imwrite(sys.argv[3],np.hstack(I))
    else:
        a,b=int(sys.argv[2]),int(sys.argv[3])
        for i in range(a,b):
            p=f'f/{i:04d}.jpg'
            if os.path.exists(p): continue
            cv2.imwrite('f/t%d.jpg'%a,fr(i/30+.0005),[1,97]);os.rename('f/t%d.jpg'%a,p)
