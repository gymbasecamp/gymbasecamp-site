static float ST[]={0,1.8f,4.3f,6.8f,9.2f,11.6f,14.0f,15.6f,17.4f};
static float burstT=-1;static V burstP;static V mouth[4];static int nm;
static void addmouth(void){}
static Po plunge(Bd*B,float k,int fr){float s=B->s;Po q=pbase(B);float e=fr?1:-1;q.p=VV(0,mx(.955f,.53f,k)*s,0);q.u=VV(0,1,.06f*k);q.f=VV(0,-.06f*k,1);int a=fr,b=!fr;float lift=.10f*sinf(3.1416f*cl(k*1.6f,0,1));
 q.foot[a]=VV(e*.11f*s,.088f*s+lift*(1-k),.42f*k*s);q.foot[b]=VV(-e*.11f*s,mx(.088f,.135f,k)*s,-.46f*k*s);q.fd[b]=VV(0,-.75f*k,1);q.kp[a]=VV(e*.08f,.1f,1);q.kp[b]=VV(-e*.05f,-.7f*k,1);
 for(int i=0;i<2;i++){float z=i?1:-1;int fw=(i!=fr);q.hand[i]=lerp(VV(z*.20f*s,1.08f*s,.14f),VV(z*.17f*s,(fw?.80f:.60f)*s,fw?.30f:-.16f),k);q.ep[i]=VV(z*.6f,-.3f,-1);}return q;}
static Po pjack(Bd*B,float k){float s=B->s;Po q=pbase(B);float h=.10f*sinf(3.1416f*k);float a=mx(.22f,2.92f,k);q.p.y+=h-.03f*(1-k);q.hd=VV(0,.12f,1);q.u=VV(0,1,-.02f);for(int i=0;i<2;i++){float e=i?1:-1;q.foot[i]=VV(e*mx(.075f,.34f,k)*s,.088f*s+h*1.05f,0);q.fd[i]=VV(e*.35f,-h*4,1);q.hand[i]=VV(e*(B->sw+.525f*sinf(a))*s,(1.395f-.525f*cosf(a))*s+h,.05f);if(k>.85f)q.hand[i].x=e*fmaxf(fabsf(q.hand[i].x),.09f);q.ep[i]=VV(e*.3f,-.2f,-1);q.kp[i]=VV(e*.4f,0,1);}return q;}
static Po pback(Bd*B,float t,int id){float s=B->s;Po q=pbase(B);float j=.004f*sinf(t*47+id*2)+.003f*sinf(t*71+id);q.p=VV(j,(.475f+.012f*sinf(t*5+id))*s,.0f);q.u=VV(j*2,1,.03f);q.f=VV(0,-.03f,1);q.hd=VV(.05f*sinf(t*2+id),.02f+.04f*sinf(t*6+id),1);
 for(int i=0;i<2;i++){float e=i?1:-1;q.foot[i]=VV(e*.14f*s,.088f*s,.43f*s);q.fd[i]=VV(e*.15f,0,1);q.kp[i]=VV(e*.12f,1,.55f);q.hand[i]=VV(-e*.13f*s,(1.18f+.02f*i)*s-.48f*s,.23f*s);q.hand[i].y=.475f*s+(.30f+.03f*i)*s;q.ep[i]=VV(e*1.f,-.35f,.5f);q.hdir[i]=VV(-e*1.f,.25f,.1f);}return q;}
static Po psitdown(Bd*B,float t){float s=B->s;Po q=pbase(B);float a=-.42f+.03f*sinf(t*5.5f);q.p=VV(0,.115f*s,0);q.u=VV(0,cosf(a),sinf(a));q.f=VV(0,-sinf(a),cosf(a));q.hd=VV(.25f,.12f+.05f*sinf(t*5.5f),1);V sc=mad(q.p,q.u,.44f*s);
 for(int i=0;i<2;i++){float e=i?1:-1;q.hand[i]=VV(e*.30f*s,.045f,-.42f*s);q.hdir[i]=VV(e*.5f,-.05f,-.6f);q.ep[i]=VV(e*.4f,.0f,-1);q.foot[i]=i?VV(.16f*s,.088f*s,.52f*s):VV(-.15f*s,.10f*s,.80f*s);q.fd[i]=i?VV(.2f,0,1):VV(-.35f,.9f,.35f);q.kp[i]=VV(e*.25f,1,.1f);}(void)sc;return q;}
static void rack(V at){O*o=&ob[no++];memset(o,0,sizeof*o);for(int i=0;i<NG;i++)o->g[i].k=.02f;o->alb[METAL]=VV(.04f,.042f,.05f);o->alb[ACC]=VV(.46f,.115f,.045f);
 for(int i=0;i<2;i++){float x=i?1.05f:-1.05f;P(o,0,add(at,VV(x,.02f,0)),add(at,VV(x,2.2f,0)),.045f,.045f,METAL);P(o,0,add(at,VV(x,.02f,.5f)),add(at,VV(x,.02f,-.5f)),.04f,.04f,METAL);P(o,0,add(at,VV(x,1.3f,.0f)),add(at,VV(x,1.3f,.16f)),.05f,.05f,ACC);}
 P(o,1,add(at,VV(-1.05f,2.2f,0)),add(at,VV(1.05f,2.2f,0)),.04f,.04f,METAL);
 P(o,2,add(at,VV(-1.5f,1.36f,.16f)),add(at,VV(1.5f,1.36f,.16f)),.016f,.016f,METAL);
 finish(o);}
static void bench(V at){O*o=&ob[no++];memset(o,0,sizeof*o);for(int i=0;i<NG;i++)o->g[i].k=.015f;o->alb[METAL]=VV(.04f,.042f,.05f);o->alb[ACC]=VV(.05f,.055f,.075f);
 P(o,0,add(at,VV(-.5f,.42f,0)),add(at,VV(.5f,.42f,0)),.13f,.13f,ACC);
 for(int i=0;i<2;i++){float x=i?.38f:-.38f;P(o,1,add(at,VV(x,.02f,.12f)),add(at,VV(x,.32f,0)),.03f,.03f,METAL);P(o,1,add(at,VV(x,.02f,-.12f)),add(at,VV(x,.32f,0)),.03f,.03f,METAL);}
 finish(o);}
static void kbell(V at,float r){O*o=&ob[no++];memset(o,0,sizeof*o);for(int i=0;i<NG;i++)o->g[i].k=.01f;o->alb[METAL]=VV(.03f,.032f,.04f);o->alb[ACC]=VV(.46f,.115f,.045f);
 P(o,0,add(at,VV(0,r,0)),add(at,VV(0,r+.01f,0)),r,r,ACC);P(o,1,add(at,VV(-r*.5f,2*r,0)),add(at,VV(-r*.55f,2.7f*r,0)),r*.16f,r*.16f,METAL);P(o,1,add(at,VV(r*.5f,2*r,0)),add(at,VV(r*.55f,2.7f*r,0)),r*.16f,r*.16f,METAL);P(o,1,add(at,VV(-r*.55f,2.7f*r,0)),add(at,VV(r*.55f,2.7f*r,0)),r*.16f,r*.16f,METAL);finish(o);}
static void props(float x0){rack(VV(x0-1.6f,0,-3.6f));bench(VV(x0+1.5f,0,-3.1f));kbell(VV(x0+2.5f,0,-2.8f),.12f);kbell(VV(x0+2.85f,0,-2.6f),.14f);}
/* kind: 0 squat 1 lunge 2 pushup 3 jack 4 jump ; l local time ; per */
static void act(int kind,float l,float per,float yM,V aM,float yG,V aG){
 for(int w=0;w<2;w++){Bd*B=&bd[w];float lw=l-(w?.05f:0);if(lw<0)lw=0;float yw=w?yG:yM;V at=w?aG:aM;Po q;
  if(kind==0){float c=cyc(lw,per);q=psquat(B,c);for(int i=0;i<2;i++){float e=i?1:-1;float hf=1-ss(.06f,.36f,c);V tg=VV(e*.13f,1.47f,.485f);q.hand[i]=lerp(q.hand[i],tg,hf);q.hdir[i]=lerp(q.hdir[i],VV(e*.05f,1,.18f),hf);q.ep[i]=lerp(q.ep[i],VV(e*.6f,-1,0),hf);}}
  else if(kind==1){float q0=lw/per;int n=floorf(q0+.12f);float c=cyc(q0+.12f,1.f);c=ss(.03f,.85f,c);q=plunge(B,c,(n+w)&1);q.hd=VV(0,.05f,1);}
  else if(kind==2){float c=cyc(lw,per);q=ppush(B,c);q.hd=nrm(VV(0,.02f,1));}
  else if(kind==3){float c=ss(.04f,.96f,cyc(lw+.05f,per));q=pjack(B,c);}
  else{float u=lw/per;u-=floorf(u);float h=.30f*4*u*(1-u);q=pjump(B,h);}
  person(w,q,yw,at,kind==4||kind==3);}}
static int cardmode=0;static void setup0(float t){no=0;nm=0;T=t;hot=0;bri=0;burstT=-1;nmat=0;WWf=WWg;for(shot=0;shot<8&&t>=ST[shot+1];shot++);float l=t-ST[shot],D=ST[shot+1]-ST[shot],k=l/D;F=1960;BZ=-4.6f;CKA=0;dw=0;sunA=0;
 SD=nrm(VV(0,.3f,-1));L1=nrm(VV(-.45f,.85f,.55f));Lc=VV(3.3f,3.15f,2.85f);L2=nrm(VV(.55f,.35f,-.75f));L2c=VV(1.0f,1.2f,1.6f);FG=VV(.20f,.21f,.24f);
 Bd*M=&bd[0],*G_=&bd[1];
 if(shot==0){cp=VV(mx(-.7f,.25f,ez(k)),mx(.85f,1.15f,ez(k)),mx(7.0f,5.3f,ez(k)));ct=VV(0,1.2f,0);
  float bn=fabsf(sinf(t*5.2f));for(int w=0;w<2;w++){Bd*B=&bd[w];Po q=pbase(B);q.p.y+=.035f*bn*ss(.3f,1.f,l);for(int i=0;i<2;i++){q.foot[i].y+=.03f*bn*ss(.3f,1,l);float e=i?1:-1;float sw=sinf(t*5.2f+i*3.1416f)*.10f;q.hand[i]=VV(e*(B->sw+.09f)*B->s,(.93f+.22f*ss(.2f,.9f,l))*B->s,.10f+sw);q.ep[i]=VV(e*.6f,-.4f,-1);}
   person(w,q,w?-.35f:.35f,VV(w?.55f:-.55f,0,0),1);}
  float mm[2][5]={{-.55f,0,.55f,.42f,0},{.55f,0,.55f,.42f,0}};memcpy(mt_,mm,sizeof mm);nmat=2;props(0);}
 if(shot==1){cp=VV(mx(1.9f,.4f,ez(k)),mx(.75f,.95f,k),mx(4.2f,4.5f,k));ct=VV(0,.82f,0);act(0,l,.48f,.42f,VV(-.55f,0,0),-.42f,VV(.55f,0,0));float mm[2][5]={{-.55f,0,.55f,.42f,0},{.55f,0,.55f,.42f,0}};memcpy(mt_,mm,sizeof mm);nmat=2;props(-.4f);}
 if(shot==2){cp=VV(mx(1.0f,-1.0f,ez(k)),.62f,mx(4.6f,4.1f,k));ct=VV(0,.78f,0);act(1,l,.52f,1.5708f,VV(-.45f,0,-.55f),1.5708f,VV(.3f,0,.5f));props(.2f);}
 if(shot==3){cp=VV(mx(2.1f,.9f,ez(k)),mx(.42f,.55f,k),mx(2.7f,2.9f,k));ct=VV(.40f,.30f,-.40f);act(2,l,.50f,1.5708f,VV(.55f,0,-1.15f),1.5708f,VV(.85f,0,.20f));props(-.5f);}
 if(shot==4){cp=VV(mx(-.5f,.5f,ez(k)),mx(1.7f,1.25f,ez(k)),mx(4.7f,4.2f,k));ct=VV(0,.98f,0);act(3,l,.48f,.15f,VV(-.62f,0,0),-.15f,VV(.62f,0,0));float mm[2][5]={{-.62f,0,.55f,.42f,0},{.62f,0,.55f,.42f,0}};memcpy(mt_,mm,sizeof mm);nmat=2;props(.3f);}
 if(shot==5){cp=VV(mx(-.9f,.6f,ez(k)),mx(.20f,.30f,k),mx(3.7f,3.4f,k));ct=VV(0,1.25f,0);act(4,l,.48f,.2f,VV(-.6f,0,0),-.2f,VV(.6f,0,0));props(-.2f);}
 if(shot==6){int id=(int)floorf(l/.53f);if(id>2)id=2;float ll=l-id*.53f;
  if(id==0){cp=VV(2.4f,.65f,2.2f);ct=VV(0,.42f,0);act(0,ll+.1f,.44f,1.0f,VV(-.5f,0,0),-1.0f,VV(.5f,0,0));}
  if(id==1){cp=VV(-1.5f,2.5f,3.4f);ct=VV(0,.62f,0);act(3,ll,.45f,.1f,VV(-.6f,0,0),-.1f,VV(.6f,0,0));}
  if(id==2){cp=VV(.5f,.22f,4.2f);ct=VV(0,1.0f,0);act(4,ll+.1f,.45f,.15f,VV(-.6f,0,0),-.15f,VV(.6f,0,0));}
  props(0);}
 if(shot==7){cp=VV(mx(-.5f,-.1f,ez(k)),mx(1.0f,1.08f,k),mx(6.3f,5.7f,k));ct=VV(0,1.15f,0);Po a=psitdown(M,t);person(0,a,.32f,VV(-.55f,0,-.15f),1);
  Po b=pcheer(G_,t*.55f,0);b.hand[0]=VV(-.23f*G_->s,1.0f*G_->s,.03f);b.ep[0]=VV(-1,0,-.4f);b.hdir[0]=VV(1,-.2f,.5f);b.hd=VV(-.35f,.06f,1);person(1,b,-.22f,VV(.55f,0,0),1);
  if(l>.25f&&l<.25f+.4f){burstT=(l-.25f)*.75f;burstP=VV(0,2.2f,.14f);}props(0);}
 cp.x+=.008f*sinf(t*2.3f);cp.y+=.006f*sinf(t*3.1f+1);
 if(cardmode==5){no=0;props(0);cp=VV(2.75f,.62f,-.9f);ct=VV(2.7f,.28f,-2.8f);}
 cz=nrm(sub(ct,cp));cx=nrm(cross(cz,VV(0,1,0)));cyy=cross(cx,cz);}

void setcard(int c){cardmode=c;}
static void setup(float t){setup0(cardmode?1.3f:t);if(!cardmode)return;
 Bd*M=&bd[0],*G_=&bd[1];
 if(cardmode==1){cp=VV(.2f,1.0f,3.9f);ct=VV(0,1.0f,0);}
 if(cardmode==2){no=0;Po a=pbase(M);for(int i=0;i<2;i++){float e=i?1:-1;a.hand[i]=VV(e*(M->sw+.16f)*M->s,1.12f*M->s,.12f);a.ep[i]=VV(e*.7f,-.3f,-1);}person(0,a,.42f,VV(0,0,0),1);props(0);cp=VV(1.05f,1.42f,2.25f);ct=VV(0,1.28f,0);}
 if(cardmode==3){no=0;Po a=psquat(G_,1.0f);for(int i=0;i<2;i++){float e=i?1:-1;a.hand[i]=lerp(a.hand[i],VV(e*.13f,1.0f,.485f),.0f);}person(1,a,1.5708f,VV(0,0,0),1);props(-.6f);cp=VV(.55f,.62f,3.1f);ct=VV(0,.58f,0);}
 if(cardmode==4){no=0;Po a=pbase(M);person(0,a,.5f,VV(0,0,0),1);props(0);cp=VV(1.15f,.46f,2.5f);ct=VV(0,.22f,0);}
 if(cardmode==5){no=0;props(0);cp=VV(2.75f,.62f,-.9f);ct=VV(2.7f,.28f,-2.8f);}
 cz=nrm(sub(ct,cp));cx=nrm(cross(cz,VV(0,1,0)));cyy=cross(cx,cz);}
