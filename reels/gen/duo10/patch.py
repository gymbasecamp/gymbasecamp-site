s=open('r.c').read()
def cut(a,b,new):
    global s
    i=s.index(a);j=s.index(b,i);s=s[:i]+new+s[j:]
def rep(a,b,n=1):
    global s
    assert s.count(a)>=1,a[:60]
    s=s.replace(a,b)
# outfits
rep('{1.02f,1.16f,.200f,.092f,0,0,0,0,{.50f,.29f,.19f},{.80f,.76f,.68f},{.030f,.038f,.065f},{.75f,.72f,.66f},{.022f,.017f,.015f},{.06f,.075f,.12f}}',
    '{1.03f,1.10f,.196f,.090f,0,0,1,2,{.50f,.29f,.19f},{.46f,.115f,.045f},{.030f,.036f,.055f},{.78f,.74f,.66f},{.022f,.017f,.015f},{.05f,.06f,.09f}}')
rep('{.945f,.86f,.152f,.098f,1,1,1,1,{.62f,.39f,.27f},{.055f,.075f,.14f},{.055f,.075f,.14f},{.80f,.77f,.70f},{.055f,.028f,.017f},{.8f,.76f,.68f}}',
    '{.955f,.87f,.152f,.098f,1,1,1,2,{.62f,.39f,.27f},{.78f,.73f,.64f},{.085f,.125f,.25f},{.80f,.77f,.70f},{.055f,.028f,.017f},{.46f,.115f,.045f}}')
# long sleeves
i=s.index(' /* arms */');j=s.index('V fd=nrm(sub(hn,el));',i);a=s[i:j]
a=a.replace('V ud=nrm(sub(el,a));','V ud=nrm(sub(el,a));int AM=B->sl==2?SHIRT:SKIN;').replace(',SKIN)',',AM)').replace('if(B->sl==0)','if(B->sl!=1)')
a=a.replace('i?ACC:SOCK','B->sl==2?SHIRT:i?ACC:SOCK').replace('.0305f*g,.0295f*g','(B->sl==2?.037f:.0305f)*g,(B->sl==2?.035f:.0295f)*g')
s=s[:i]+a+s[j:]
# environment
cut('static V sky(V d)','static V env(V a,V b',open('env.c').read())
cut('static V shade(','static V hitcol(',open('shade.c').read())
cut('static V flr(V ro,V rd,float t,int*id){','static V trc(V ro,V rd,float*dep,int*id){float tm',open('flr.c').read())
rep('float fg=1-expf(-fmaxf(tm-6,0)*.04f);return lerp(c,VV(.012f,.019f,.040f),fg);','float fg=1-expf(-fmaxf(tm-6,0)*.03f);return lerp(c,FG,fg);')
rep('*dep=1e3;*id=3000;return bg;}','*dep=1e3;*id=3000;return clock_(bg,rd);}')
cut('static float ST[]','static float*hdr,*dpt;',open('shots.c').read())
# sprites
i=s.index(' /* tree lights */');j=s.index(' /* breath */');s=s[:i]+s[j:]
i=s.index(' /* snow */');j=s.index(' /* bloom */');s=s[:i]+open('fx.c').read()+s[j:]
rep('VV(.5f,.6f,.8f),.10f*(1-a)','lerp(VV(.4f,.5f,.75f),VV(1.3f,.75f,.45f),dw),.10f*(1-a)')
rep('static V cp,ct,L1','static float WWg=1080;static V cp,ct,L1');rep('unsigned char*out){WW=w;','unsigned char*out){WWg=w;WW=w;')
open('k.c','w').write(s)
