import r,cv2,numpy as np,sys,subprocess,time
ts=[float(x) for x in sys.argv[1:]]
subprocess.run(['node','ov.js']+sys.argv[1:],check=True)
def comp(b,o):
    a=o[...,3:].astype(np.uint16);return ((b.astype(np.uint16)*(255-a)+o[...,:3].astype(np.uint16)*a+127)//255).astype(np.uint8)
I=[]
for i,t in enumerate(ts):
    a=time.time();r.L.setcov(int(t<0));f=comp(r.fr(12.95 if t<0 else t),cv2.imread(f'o/k{i}.png',-1));print(t,time.time()-a);cv2.imwrite(f'p{i}.png',f);I.append(cv2.resize(f,(432,768),interpolation=3))
cv2.imwrite('a.png',np.hstack(I))
