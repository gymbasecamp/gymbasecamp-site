import r,cv2,numpy as np,sys,subprocess
s=float(sys.argv[1]);out=sys.argv[2];ts=sys.argv[3:]
subprocess.run(['node','ov.js']+ts,check=True);I=[];w,h=int(1080*s)//4*4,int(1920*s)//4*4
for i,t in enumerate(ts):
    b=r.fr(float(t),w,h);o=cv2.resize(cv2.imread(f'o/k{i}.png',-1),(w,h),interpolation=3).astype(np.float32)
    a=o[...,3:]/255;I.append((b*(1-a)+o[...,:3]*a).astype(np.uint8))
cv2.imwrite(out,np.hstack(I))
