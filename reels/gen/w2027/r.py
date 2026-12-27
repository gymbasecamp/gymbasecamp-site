import ctypes,numpy as np,cv2,sys,time,os
from PIL import Image,ImageDraw,ImageFont
G='/home/claude/gymbasecamp-site/reels/gen/fonts/'
L=ctypes.CDLL('/home/claude/w2027/k.lib')
def atl():
    a=Image.new('L',(1024,512));d=ImageDraw.Draw(a);f=ImageFont.truetype(G+'BigShoulders-Bold.ttf',230)
    for i in range(10):
        t=Image.new('L',(300,300));q=ImageDraw.Draw(t);q.text((60,20),str(i),font=f,fill=255);t=t.crop(t.getbbox());w=88 if i!=1 else 46
        t=t.resize((w,196),Image.LANCZOS);a.paste(t,(i*100+50-w//2,2))
    b=Image.new('L',(1024,512));q=ImageDraw.Draw(b);f=ImageFont.truetype(G+'BigShoulders-Bold.ttf',330);q.text((512,170),'GB',font=f,fill=255,anchor='mm');f=ImageFont.truetype(G+'BigShoulders-Bold.ttf',150);q.text((512,405),'BASECAMP',font=f,fill=255,anchor='mm')
    for i,x in enumerate((a,b)): L.setatl(i,np.asarray(x,np.uint8).tobytes())
atl()
def fr(t,w=1080,h=1920):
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
