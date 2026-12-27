import cv2,numpy as np,subprocess,os
out='GYM_BASECAMP_2027개_릴스.mp4'
p=subprocess.Popen('ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s 1080x1920 -r 30 -i - -vf scale=out_color_matrix=bt709:out_range=tv -c:v libx264 -preset medium -crf 16 -maxrate 18M -bufsize 30M -pix_fmt yuv420p -color_primaries bt709 -color_trc bt709 -colorspace bt709 -movflags +faststart tmp.mp4'.split(),stdin=subprocess.PIPE)
for i in range(519):
    b=cv2.imread(f'f/{i:04d}.jpg');o=cv2.imread(f'o/{i:04d}.png',-1);a=cv2.merge([o[...,3]]*3)
    f=cv2.add(cv2.multiply(b,255-a,scale=1/255),cv2.multiply(o[...,:3],a,scale=1/255));p.stdin.write(f[...,::-1].tobytes())
p.stdin.close();assert p.wait()==0;os.rename('tmp.mp4',out)
