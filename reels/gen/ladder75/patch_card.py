import re
s=open('k.c').read()
def cut(a,b,new):
    global s
    i=s.index(a);j=s.index(b,i);s=s[:i]+new+s[j:]
def rep(a,b):
    global s
    assert a in s,a[:70]
    s=s.replace(a,b)
# outfits
s=re.sub(r'\{1\.03f,1\.10f,.*?\}\}','{1.03f,1.10f,.196f,.090f,0,0,0,1,{.50f,.29f,.19f},{.80f,.78f,.72f},{.028f,.034f,.055f},{.46f,.115f,.045f},{.022f,.017f,.015f},{.80f,.78f,.72f}}',s,count=1)
s=re.sub(r'\{\.955f,\.87f,.*?\}\}','{.955f,.87f,.152f,.098f,1,1,1,0,{.62f,.39f,.27f},{.15f,.19f,.28f},{.040f,.046f,.070f},{.80f,.78f,.72f},{.055f,.028f,.017f},{.46f,.115f,.045f}}',s,count=1)
# sky+walls (indoor daytime gym)
cut('static V sky(V d)','static V envp(V ro',open('env2.c').read())
rep('float pu=ss(.50f,.54f,fb+.10f*(ff-.45f));','float pu=0;(void)ff;')
rep('V al=mul(VV(.030f,.082f,.064f),.75f+.55f*fi);al=lerp(al,VV(.115f,.115f,.12f),wr*.55f);','V al=mul(VV(.060f,.062f,.070f),.75f+.55f*fi);al=lerp(al,VV(.14f,.14f,.15f),wr*.10f);')
rep('(mat?.25f:mx(.55f,1.15f,pu))','(mat?.10f:mx(.09f,1.15f,pu))')
rep('V up=lerp(VV(.08f,.105f,.21f),VV(.21f,.19f,.27f),dw),dn=lerp(VV(.032f,.034f,.05f),VV(.12f,.08f,.065f),dw);','V up=VV(.30f,.33f,.38f),dn=VV(.13f,.12f,.11f);')
rep('lerp(VV(.15f,.17f,.32f),VV(1.5f,.62f,.25f),dw*bk)','lerp(VV(.30f,.33f,.42f),VV(1.05f,1.0f,.92f),bk*.6f)')
cut('static float ST[]','static float*hdr,*dpt;',open('shots2.c').read())
i=s.index(' /* golden dust */');j=s.index(' if(burstT>=0)for',i);s=s[:i]+s[j:]
s=s.replace('float fg=1-expf(-fmaxf(tm-6,0)*.03f);return lerp(c,FG,fg);','float fg=1-expf(-fmaxf(tm-14,0)*.03f);return lerp(c,FG,fg);')
open('card/kc.c','w').write(s)
