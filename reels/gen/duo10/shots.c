static float ST[]={0,2.2f,4.3f,6.4f,8.2f,10.1f,12.0f,13.5f,16.6f};
static float burstT=-1;static V burstP;static V mouth[4];static int nm;
static void addmouth(void){O*o=&ob[no-1];if(nm<4)mouth[nm++]=mad(mad(o->hc,o->hf,.15f),o->hu,-.05f);}
static void tank(V at){O*o=&ob[no++];memset(o,0,sizeof*o);for(int i=0;i<NG;i++)o->g[i].k=.02f;o->alb[METAL]=VV(.035f,.045f,.07f);o->alb[ACC]=VV(.10f,.22f,.40f);
 for(int i=0;i<4;i++){float x=i&1?.42f:-.42f,z=i&2?.42f:-.42f;P(o,0,add(at,VV(x,.02f,z)),add(at,VV(x,.75f,z)),.035f,.035f,METAL);P(o,0,add(at,VV(x,.7f,z)),add(at,VV(i&2?-x:x,.7f,i&2?z:-z)),.03f,.03f,METAL);}
 P(o,1,add(at,VV(0,1.33f,0)),add(at,VV(0,1.72f,0)),.60f,.60f,ACC);for(int k=0;k<16;k++)for(int j=0;j<2;j++){float a=k*.3927f,b=a+.3927f;P(o,2,add(at,VV(cosf(a)*.60f,1.35f+.36f*j,sinf(a)*.60f)),add(at,VV(cosf(b)*.60f,1.35f+.36f*j,sinf(b)*.60f)),.025f,.025f,ACC);}
 P(o,3,add(at,VV(0,2.3f,0)),add(at,VV(0,2.38f,0)),.16f,.16f,ACC);P(o,4,add(at,VV(.5f,.06f,.5f)),add(at,VV(.5f,1.1f,.5f)),.028f,.028f,METAL);finish(o);}
static Po plunge(Bd*B,float k,int fr){float s=B->s;Po q=pbase(B);float e=fr?1:-1;q.p=VV(0,mx(.955f,.53f,k)*s,0);q.u=VV(0,1,.06f*k);q.f=VV(0,-.06f*k,1);int a=fr,b=!fr;float lift=.10f*sinf(3.1416f*cl(k*1.6f,0,1));
 q.foot[a]=VV(e*.11f*s,.088f*s+lift*(1-k),.42f*k*s);q.foot[b]=VV(-e*.11f*s,mx(.088f,.135f,k)*s,-.46f*k*s);q.fd[b]=VV(0,-.75f*k,1);q.kp[a]=VV(e*.08f,.1f,1);q.kp[b]=VV(-e*.05f,-.7f*k,1);
 for(int i=0;i<2;i++){float z=i?1:-1;int fw=(i!=fr);q.hand[i]=lerp(VV(z*.20f*s,1.08f*s,.14f),VV(z*.17f*s,(fw?.80f:.60f)*s,fw?.30f:-.16f),k);q.ep[i]=VV(z*.6f,-.3f,-1);}return q;}
static Po pjack(Bd*B,float k){float s=B->s;Po q=pbase(B);float h=.10f*sinf(3.1416f*k);float a=mx(.22f,2.92f,k);q.p.y+=h-.03f*(1-k);q.hd=VV(0,.12f,1);q.u=VV(0,1,-.02f);for(int i=0;i<2;i++){float e=i?1:-1;q.foot[i]=VV(e*mx(.075f,.34f,k)*s,.088f*s+h*1.05f,0);q.fd[i]=VV(e*.35f,-h*4,1);q.hand[i]=VV(e*(B->sw+.525f*sinf(a))*s,(1.395f-.525f*cosf(a))*s+h,.05f);if(k>.85f)q.hand[i].x=e*fmaxf(fabsf(q.hand[i].x),.09f);q.ep[i]=VV(e*.3f,-.2f,-1);q.kp[i]=VV(e*.4f,0,1);}return q;}
static Po pback(Bd*B,float t,int id){float s=B->s;Po q=pbase(B);float j=.004f*sinf(t*47+id*2)+.003f*sinf(t*71+id);q.p=VV(j,(.475f+.012f*sinf(t*5+id))*s,.0f);q.u=VV(j*2,1,.03f);q.f=VV(0,-.03f,1);q.hd=VV(.05f*sinf(t*2+id),.02f+.04f*sinf(t*6+id),1);
 for(int i=0;i<2;i++){float e=i?1:-1;q.foot[i]=VV(e*.14f*s,.088f*s,.43f*s);q.fd[i]=VV(e*.15f,0,1);q.kp[i]=VV(e*.12f,1,.55f);q.hand[i]=VV(-e*.13f*s,(1.18f+.02f*i)*s-.48f*s,.23f*s);q.hand[i].y=.475f*s+(.30f+.03f*i)*s;q.ep[i]=VV(e*1.f,-.35f,.5f);q.hdir[i]=VV(-e*1.f,.25f,.1f);}return q;}
static Po psitdown(Bd*B,float t){float s=B->s;Po q=pbase(B);float a=-.42f+.03f*sinf(t*5.5f);q.p=VV(0,.115f*s,0);q.u=VV(0,cosf(a),sinf(a));q.f=VV(0,-sinf(a),cosf(a));q.hd=VV(.25f,.12f+.05f*sinf(t*5.5f),1);V sc=mad(q.p,q.u,.44f*s);
 for(int i=0;i<2;i++){float e=i?1:-1;q.hand[i]=VV(e*.30f*s,.045f,-.42f*s);q.hdir[i]=VV(e*.5f,-.05f,-.6f);q.ep[i]=VV(e*.4f,.0f,-1);q.foot[i]=i?VV(.16f*s,.088f*s,.52f*s):VV(-.15f*s,.10f*s,.80f*s);q.fd[i]=i?VV(.2f,0,1):VV(-.35f,.9f,.35f);q.kp[i]=VV(e*.25f,1,.1f);}(void)sc;return q;}
static void setup(float t){no=0;nm=0;T=t;hot=0;bri=0;burstT=-1;nmat=0;WWf=WWg;for(shot=0;shot<7&&t>=ST[shot+1];shot++);float l=t-ST[shot],D=ST[shot+1]-ST[shot],k=l/D;F=1960;BZ=-4.6f;CKA=(shot>=1&&shot<=6)?.93f:0;
 static const float ds[9]={0,.16f,.34f,.52f,.68f,.82f,.97f,1,1};dw=mx(ds[shot],shot==5?1.0f:ds[shot+1],shot==5?ez(k):k);float el=mx(-.075f,shot==7?.105f:.155f,powf(dw,.85f));sunA=0;
 if(shot==2)sunA=-.06f;if(shot==7)sunA=.13f;SD=nrm(VV(sinf(sunA),el,-cosf(sunA)));L1=nrm(VV(SD.x+.10f,.34f,SD.z));Lc=mul(VV(1.f,.52f,.25f),3.9f*ss(.12f,.8f,dw));L2=nrm(VV(-.55f,.75f,.75f));L2c=lerp(VV(.36f,.46f,.92f),VV(.80f,.68f,.74f),dw);FG=lerp(VV(.040f,.032f,.060f),VV(.30f,.125f,.085f),dw);
 Bd*M=&bd[0],*G_=&bd[1];
 if(shot==0){cp=VV(.35f-.45f*ez(k),.62f,mx(4.9f,4.3f,eo(k)));ct=VV(0,mx(1.42f,1.50f,k),-1.f);
  /* back view: stretch, then fist bump at .95s */
  Po a=pbase(M),b=pbase(G_);float bn=fabsf(sinf(t*7.2f));float fb=ss(.70f,.95f,l)*(1-ss(1.45f,1.75f,l));
  a.p.y-=.012f*(1+sinf(t*4));for(int i=0;i<2;i++){float e=i?1:-1;V up=VV(e*.07f,(1.90f+.015f*sinf(t*6))*M->s,-.05f);a.hand[i]=lerp(up,a.hand[i],ss(.35f,.75f,l));a.hdir[i]=VV(0,1-ss(.35f,.75f,l),.01f);a.ep[i]=VV(e,0,-.2f);}
  b.p.y+=.05f*bn-.02f;for(int i=0;i<2;i++){float e=i?1:-1;b.foot[i].y+=.05f*bn;b.fd[i].y=-bn*.5f;b.hand[i]=VV(e*.20f,1.18f*G_->s+.05f*bn,.20f);b.ep[i]=VV(e*.6f,-.6f,-.4f);}
  V bp=VV(0,1.30f,-.18f);/* world */ float xA=-.47f,xB=.47f;/*yaw pi: local x -> -world x*/
  a.hand[0]=lerp(a.hand[0],VV(-(bp.x-.045f-xA),bp.y,-bp.z),fb);b.hand[1]=lerp(b.hand[1],VV(-(bp.x+.045f-xB),bp.y,-bp.z),fb);
  float lk=ss(.5f,.9f,l)*(1-ss(1.6f,2.f,l));a.hd=VV(-.9f*lk,.12f,1);b.hd=VV(.9f*lk,.16f,1);
  person(0,a,3.1416f,VV(xA,0,0),0);addmouth();person(1,b,3.1416f,VV(xB,0,0),lk>.5f);addmouth();if(l>.95f){burstT=l-.95f;burstP=VV(0,1.30f,-.18f);if(burstT>.28f)burstT=-1;}
  tank(VV(-2.75f,0,-3.4f));}
 if(shot==1){cp=VV(mx(-.75f,.25f,ez(k)),mx(.80f,.92f,k),mx(5.5f,5.0f,k));ct=VV(0,.98f,0);float per=.70f,c=powf(cyc(l,per),.9f);float hf=1-ss(.06f,.36f,c);
  for(int w=0;w<2;w++){Bd*B=&bd[w];Po q=psquat(B,c);q.kp[0].x*=.6f;q.kp[1].x*=.6f;for(int i=0;i<2;i++){float e=i?1:-1;V tg=VV(e*.13f,1.47f,.485f);q.hand[i]=lerp(q.hand[i],tg,hf);q.hdir[i]=lerp(q.hdir[i],VV(e*.05f,1,.18f),hf);q.ep[i]=lerp(q.ep[i],VV(e*.6f,-1,0),hf);}
   person(w,q,w?-1.5708f:1.5708f,VV(w?.50f:-.50f,0,0),c<.25f);addmouth();}tank(VV(-3.1f,0,-3.3f));}
 if(shot==2){cp=VV(mx(.95f,.35f,ez(k)),mx(.42f,.52f,k),mx(5.9f,5.4f,k));ct=VV(0,.66f,0);float per=1.05f,c=cyc(l+.525f*.55f,per);c=ss(.02f,.80f,c);float u=(l+.525f*.55f)/per;int side=((int)floorf(u+.5f))&1;float ph=u-floorf(u);float dd=fminf(ph,1-ph);float hf=1-ss(.10f,.24f,dd);
  for(int w=0;w<2;w++){Bd*B=&bd[w];Po q=ppush(B,c);int i=side;float e=i?1:-1;q.hand[i]=lerp(q.hand[i],VV(e*.02f,.56f,.500f),hf);q.hdir[i]=lerp(q.hdir[i],VV(0,1,.15f),hf);q.hd=nrm(VV(0,mx(-.35f,.05f,hf),1));person(w,q,w?-1.5708f:1.5708f,VV(w?.53f:-.53f,0,0),0);addmouth();}
  float mm[2][5]={{-1.13f,0,1.0f,.34f,0},{1.13f,0,1.0f,.34f,0}};memcpy(mt_,mm,sizeof mm);nmat=2;}
 if(shot==3){cp=VV(mx(3.6f,3.0f,ez(k)),mx(.78f,1.0f,k),mx(3.5f,4.1f,k));ct=VV(-.02f,.98f,-.12f);float per=.90f,q0=l/per+.12f;int n=floorf(q0);float c=cyc(q0,1.f);c=ss(.03f,.85f,c);
  L2=nrm(VV(.75f,.75f,.55f));for(int w=0;w<2;w++){Po q=plunge(&bd[w],c,(n+w)&1);q.hd=VV(w?-.1f:.1f,.05f,1);person(w,q,.95f+(w?-.06f:.06f),w?VV(.42f,0,-.62f):VV(-.42f,0,.40f),0);addmouth();}tank(VV(-3.9f,0,-.9f));}
 if(shot==4){cp=VV(mx(-.55f,.50f,ez(k)),mx(.38f,.46f,k),mx(5.3f,4.9f,k));ct=VV(0,1.12f,0);float per=.633f;for(int w=0;w<2;w++){float c=cyc(l+(w?.0f:.0f)+.05f,per);c=ss(.04f,.96f,c);person(w,pjack(&bd[w],c),w?-.12f:.12f,VV(w?.60f:-.62f,0,w?.15f:0),1);addmouth();}}
 if(shot==5){cp=VV(mx(-.55f,.10f,ez(k)),mx(.62f,.74f,k),mx(4.3f,3.45f,ez(k)));ct=VV(0,mx(.92f,.98f,k),0);for(int w=0;w<2;w++){person(w,pback(&bd[w],t,w),w?1.5708f:-1.5708f,VV(w?.125f:-.125f,0,0),0);addmouth();}}
 if(shot==6){float u=l<.42f?l/.42f*.5f:.5f+(l-.42f)/1.08f*.38f;/*apex slow*/float h=.40f*4*u*(1-u);cp=VV(mx(-.42f,.30f,k),mx(.36f,.30f,k),mx(4.5f,4.2f,k));ct=VV(0,mx(1.42f,1.60f,ss(0,.4f,l)),0);
  for(int w=0;w<2;w++){Bd*B=&bd[w];Po q=pjump(B,h);float hh=ss(.12f,.40f,l);int i=w?0:0;float yw=w?-1.25f:1.25f;V at6=VV(w?.35f:-.35f,0,0),wd=sub(VV(w?.028f:-.028f,1.70f+h,.10f),at6);V tg=VV(wd.x*cosf(yw)-wd.z*sinf(yw),wd.y,wd.x*sinf(yw)+wd.z*cosf(yw));/* one-hand five */int a6=w?0:1,o6=1-a6;float ea=a6?1:-1,eo6=-ea;q.hand[a6]=lerp(q.hand[a6],tg,hh);q.hdir[a6]=VV(0,1,.2f);q.ep[a6]=VV(ea,-.3f,.1f);q.hand[o6]=VV(eo6*.36f,1.12f*B->s+h,-.20f);q.hdir[o6]=VV(0,0,0);q.ep[o6]=VV(eo6*.4f,-.2f,-1);q.hd=VV(0,.32f,1);
   person(w,q,w?-1.25f:1.25f,at6,1);addmouth();}
  if(l>.40f){burstT=(l-.40f)*.75f;burstP=VV(0,2.20f,.14f);}}
 if(shot==7){cp=VV(mx(-.5f,-.2f,ez(k)),mx(.95f,1.0f,k),mx(6.2f,5.8f,k));ct=VV(0,mx(1.22f,1.25f,k),0);Po a=psitdown(M,t);person(0,a,.32f,VV(-.60f,0,-.15f),1);addmouth();
  Po b=pcheer(G_,t*.55f,0);b.hand[0]=VV(-.23f*G_->s,1.0f*G_->s,.03f);b.ep[0]=VV(-1,0,-.4f);b.hdir[0]=VV(1,-.2f,.5f);b.hd=VV(-.35f,.06f,1);person(1,b,-.22f,VV(.50f,0,.0f),1);addmouth();tank(VV(2.7f,0,-3.4f));}
 cp.x+=.010f*sinf(t*2.3f);cp.y+=.007f*sinf(t*3.1f+1);
 float dn=shot==0?0:shot==7?.0f:.18f;ct.y-=dn;
 cz=nrm(sub(ct,cp));cx=nrm(cross(cz,VV(0,1,0)));cyy=cross(cx,cz);}
