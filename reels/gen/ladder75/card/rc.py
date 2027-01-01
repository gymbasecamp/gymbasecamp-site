import ctypes,numpy as np,cv2,sys
from PIL import Image,ImageDraw,ImageFont
G='/home/claude/gymbasecamp-site/reels/gen/fonts/'
L=ctypes.CDLL('/home/claude/lad/card/kc.lib')
b=Image.new('L',(1024,512));q=ImageDraw.Draw(b);f=ImageFont.truetype(G+'BigShoulders-Bold.ttf',330);q.text((512,170),'GB',font=f,fill=255,anchor='mm');f=ImageFont.truetype(G+'BigShoulders-Bold.ttf',150);q.text((512,405),'BASECAMP',font=f,fill=255,anchor='mm')
L.setatl(1,np.asarray(b,np.uint8).tobytes())
L.setclk(np.zeros((1920,1080),np.uint8).tobytes())
def fr(c,w,h):
    L.setcard(c);o=np.empty((h,w,3),np.uint8);L.render(ctypes.c_float(1.0),w,h,o.ctypes.data_as(ctypes.c_void_p));return o
if __name__=='__main__':
    s=float(sys.argv[1]);w=int(1080*s)//4*4;h=int(1350*s)//4*4
    I=[fr(c,w,h) for c in (1,2,3,4)]
    cv2.imwrite('p.png',np.hstack(I))
