#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <omp.h>
typedef struct{float x,y,z;}V;
#define VV(a,b,c) ((V){(a),(b),(c)})
static inline V add(V a,V b){return VV(a.x+b.x,a.y+b.y,a.z+b.z);}
static inline V sub(V a,V b){return VV(a.x-b.x,a.y-b.y,a.z-b.z);}
static inline V mul(V a,float s){return VV(a.x*s,a.y*s,a.z*s);}
static inline V had(V a,V b){return VV(a.x*b.x,a.y*b.y,a.z*b.z);}
static inline V mad(V a,V b,float s){return VV(a.x+b.x*s,a.y+b.y*s,a.z+b.z*s);}
static inline float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static inline V cross(V a,V b){return VV(a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x);}
static inline float len(V a){return sqrtf(dot(a,a));}
static inline V nrm(V a){float l=len(a);return l>1e-8f?mul(a,1/l):VV(0,1,0);}
static inline float cl(float v,float a,float b){return v<a?a:v>b?b:v;}
static inline float mx(float a,float b,float t){return a+(b-a)*t;}
static inline V lerp(V a,V b,float t){return VV(mx(a.x,b.x,t),mx(a.y,b.y,t),mx(a.z,b.z,t));}
static inline float ss(float a,float b,float x){float t=cl((x-a)/(b-a),0,1);return t*t*(3-2*t);}
static float hsh(int x,int y,int z){unsigned h=x*374761393u+y*668265263u+z*2147483647u;h=(h^(h>>13))*1274126177u;h^=h>>16;return (h&0xffffff)/16777216.f;}
static float ns(V p){int x=floorf(p.x),y=floorf(p.y),z=floorf(p.z);float a=p.x-x,b=p.y-y,c=p.z-z;a=a*a*(3-2*a);b=b*b*(3-2*b);c=c*c*(3-2*c);
#define H(i,j,k) hsh(x+i,y+j,z+k)
 return mx(mx(mx(H(0,0,0),H(1,0,0),a),mx(H(0,1,0),H(1,1,0),a),b),mx(mx(H(0,0,1),H(1,0,1),a),mx(H(0,1,1),H(1,1,1),a),b),c);}
static float fbm(V p){return .5f*ns(p)+.27f*ns(mul(p,2.1f))+.15f*ns(mul(p,4.3f))+.08f*ns(mul(p,8.7f));}
/* ---- objects ---- */
#define NG 5
#define MP 48
enum{SKIN,SHIRT,BOT,SHOE,SOLE,HAIR,METAL,BONE,TREE,SOCK,ACC,NMAT};
typedef struct{int n;float k;float ax[MP],ay[MP],az[MP],bx[MP],by[MP],bz[MP],r1[MP],r2[MP],ib[MP];int m[MP];}G;
typedef struct{G g[NG];V c;float R;V alb[NMAT];V hc,hr,hu,hf;V cc,cr,cu,cf;int face,logo;float smile;}O;
static O ob[12];static int no;
static void P(O*o,int g,V a,V b,float r1,float r2,int m){G*q=&o->g[g];int i=q->n++;q->ax[i]=a.x;q->ay[i]=a.y;q->az[i]=a.z;q->bx[i]=b.x-a.x;q->by[i]=b.y-a.y;q->bz[i]=b.z-a.z;q->r1[i]=r1;q->r2[i]=r2-r1;q->ib[i]=1/(dot(sub(b,a),sub(b,a))+1e-9f);q->m[i]=m;}
static void finish(O*o){V lo=VV(1e9,1e9,1e9),hi=VV(-1e9,-1e9,-1e9);
 for(int g=0;g<NG;g++)for(int i=0;i<o->g[g].n;i++)for(int e=0;e<2;e++){G*q=&o->g[g];float r=q->r1[i]+e*q->r2[i];V p=VV(q->ax[i]+e*q->bx[i],q->ay[i]+e*q->by[i],q->az[i]+e*q->bz[i]);
 lo=VV(fminf(lo.x,p.x-r),fminf(lo.y,p.y-r),fminf(lo.z,p.z-r));hi=VV(fmaxf(hi.x,p.x+r),fmaxf(hi.y,p.y+r),fmaxf(hi.z,p.z+r));}
 o->c=mul(add(lo,hi),.5f);o->R=len(sub(hi,lo))*.5f+.02f;}
static inline float gd(const G*q,V p,int*m){float d[MP];int n=q->n;
 for(int i=0;i<n;i++){float x=p.x-q->ax[i],y=p.y-q->ay[i],z=p.z-q->az[i];float h=(x*q->bx[i]+y*q->by[i]+z*q->bz[i])*q->ib[i];h=h<0?0:h>1?1:h;x-=q->bx[i]*h;y-=q->by[i]*h;z-=q->bz[i]*h;d[i]=sqrtf(x*x+y*y+z*z)-(q->r1[i]+q->r2[i]*h);}
 float r=1e9,b=1e9,k=q->k;int bi=0;for(int i=0;i<n;i++){if(d[i]<b){b=d[i];bi=i;}float h=k-fabsf(r-d[i]);float mn=r<d[i]?r:d[i];r=h>0?mn-h*h/(4*k):mn;}
 if(m&&n)*m=q->m[bi];return r;}
static float od(const O*o,V p,int*m){float b=1e9;for(int g=0;g<NG;g++)if(o->g[g].n){int mm=0;float d=gd(&o->g[g],p,&mm);if(d<b){b=d;if(m)*m=mm;}}return b;}
static void cullray(const O*o,V ro,V rd,O*c,float ex){for(int g=0;g<NG;g++){const G*q=&o->g[g];G*w=&c->g[g];w->k=q->k;int n=0;float marg=q->k+ex;
 for(int i=0;i<q->n;i++){float hx=q->ax[i]+.5f*q->bx[i]-ro.x,hy=q->ay[i]+.5f*q->by[i]-ro.y,hz=q->az[i]+.5f*q->bz[i]-ro.z;float t=hx*rd.x+hy*rd.y+hz*rd.z;float d2=hx*hx+hy*hy+hz*hz-t*t;float R=.5f*sqrtf(1/q->ib[i])+fmaxf(q->r1[i],q->r1[i]+q->r2[i])+marg;
 if(d2<R*R){w->ax[n]=q->ax[i];w->ay[n]=q->ay[i];w->az[n]=q->az[i];w->bx[n]=q->bx[i];w->by[n]=q->by[i];w->bz[n]=q->bz[i];w->r1[n]=q->r1[i];w->r2[n]=q->r2[i];w->ib[n]=q->ib[i];w->m[n]=q->m[i];n++;}}w->n=n;}}
static void cullpt(const O*o,V p,O*c,float ex){for(int g=0;g<NG;g++){const G*q=&o->g[g];G*w=&c->g[g];w->k=q->k;int n=0;
 for(int i=0;i<q->n;i++){float hx=q->ax[i]+.5f*q->bx[i]-p.x,hy=q->ay[i]+.5f*q->by[i]-p.y,hz=q->az[i]+.5f*q->bz[i]-p.z;float R=.5f*sqrtf(1/q->ib[i])+fmaxf(q->r1[i],q->r1[i]+q->r2[i])+q->k+ex;
 if(hx*hx+hy*hy+hz*hz<R*R){w->ax[n]=q->ax[i];w->ay[n]=q->ay[i];w->az[n]=q->az[i];w->bx[n]=q->bx[i];w->by[n]=q->by[i];w->bz[n]=q->bz[i];w->r1[n]=q->r1[i];w->r2[n]=q->r2[i];w->ib[n]=q->ib[i];w->m[n]=q->m[i];n++;}}w->n=n;}}
static int bs(const O*o,V ro,V rd,float*a,float*b){V q=sub(o->c,ro);float t=dot(q,rd),d=dot(q,q)-t*t,R=o->R*o->R;if(d>R)return 0;float h=sqrtf(R-d);*a=t-h;*b=t+h;if(*b<0)return 0;if(*a<0)*a=0;return 1;}
static float trace(V ro,V rd,float tm,int*oi,int*mt,int low){*oi=-1;O c;for(int i=0;i<no;i++){float a,b;if(!bs(&ob[i],ro,rd,&a,&b)||a>tm)continue;cullray(&ob[i],ro,rd,&c,.004f);int s=0;for(int g=0;g<NG;g++)s+=c.g[g].n;if(!s)continue;if(b>tm)b=tm;float t=a;int N=low?40:90;for(int j=0;j<N&&t<b;j++){float d=od(&c,mad(ro,rd,t),0);if(d<.0006f+.00015f*t){int m=0;od(&c,mad(ro,rd,t),&m);tm=t;*oi=i;*mt=m;break;}t+=d*.93f;}}return tm;}
static float shad(V p,V l,float kk){float r=1;O c;for(int i=0;i<no;i++){float a,b;if(!bs(&ob[i],p,l,&a,&b))continue;cullray(&ob[i],p,l,&c,.12f);int s=0;for(int g=0;g<NG;g++)s+=c.g[g].n;if(!s)continue;float t=fmaxf(a,.015f);for(int j=0;j<34&&t<b;j++){float d=od(&c,mad(p,l,t),0);float q=kk*d/t;if(q<r)r=q;if(r<.01f)return 0;t+=cl(d,.018f,.25f);}}r=cl(r,0,1);return r*r*(3-2*r);}
static float ao(V p,V n){float o=0,w=1.5f;static const float hs[4]={.03f,.09f,.2f,.38f};for(int j=0;j<4;j++){float h=hs[j];V q=mad(p,n,h);float d=q.y;for(int i=0;i<no;i++){float e=len(sub(q,ob[i].c))-ob[i].R;if(e<h){O c;cullpt(&ob[i],q,&c,h);float dd=od(&c,q,0);if(dd<d)d=dd;}}o+=w*fmaxf(h-d,0)/h*.25f;w*=.82f;}return cl(1-o,0,1);}
/* ---- rig ---- */
typedef struct{V p,u,f,hd,hand[2],foot[2],fd[2],kp[2],ep[2],hdir[2];}Po;
typedef struct{float s,g,sw,hip;int fem,hair,leg,sl;V skin,shirt,bot,shoe,hc,acc;}Bd;
static Bd bd[4]={
 {1.03f,1.10f,.196f,.090f,0,0,1,2,{.50f,.29f,.19f},{.46f,.115f,.045f},{.030f,.036f,.055f},{.78f,.74f,.66f},{.022f,.017f,.015f},{.05f,.06f,.09f}},
 {.955f,.87f,.152f,.098f,1,1,1,2,{.62f,.39f,.27f},{.78f,.73f,.64f},{.085f,.125f,.25f},{.80f,.77f,.70f},{.055f,.028f,.017f},{.46f,.115f,.045f}},
 {1.07f,.98f,.186f,.088f,0,2,0,1,{.235f,.125f,.078f},{.13f,.165f,.26f},{.62f,.59f,.53f},{.05f,.06f,.09f},{.012f,.010f,.010f},{.80f,.76f,.68f}},
 {.97f,.95f,.160f,.104f,1,3,1,0,{.55f,.33f,.22f},{.36f,.41f,.52f},{.028f,.034f,.055f},{.70f,.68f,.62f},{.02f,.014f,.012f},{.10f,.12f,.19f}}};
static V ik(V a,V*t,float l1,float l2,V pole){V d=sub(*t,a);float L=len(d),M=(l1+l2)*.9985f;if(L>M){d=mul(d,M/L);*t=add(a,d);L=M;}if(L<fabsf(l1-l2)+.02f)L=fabsf(l1-l2)+.02f;V n=nrm(d);float x=(l1*l1-l2*l2+L*L)/(2*L),h=sqrtf(fmaxf(l1*l1-x*x,0));V q=nrm(mad(pole,n,-dot(pole,n)));return mad(mad(a,n,x),q,h);}
static V W(V p,float cy,float sy,V o){return VV(o.x+p.x*cy+p.z*sy,o.y+p.y,o.z-p.x*sy+p.z*cy);}
static void person(int b,Po q,float yaw,V at,float smile){O*o=&ob[no++];memset(o,0,sizeof*o);Bd*B=&bd[b];float s=B->s,g=B->g*s,cy=cosf(yaw),sy=sinf(yaw);
 o->alb[SKIN]=B->skin;o->alb[SHIRT]=B->shirt;o->alb[BOT]=B->bot;o->alb[SHOE]=B->shoe;o->alb[SOLE]=VV(.85f,.82f,.76f);o->alb[HAIR]=B->hc;o->alb[SOCK]=VV(.8f,.77f,.7f);o->alb[ACC]=B->acc;
 o->g[0].k=.036f*s;o->g[1].k=.055f*s;o->g[2].k=.02f*s;o->g[3].k=.03f*s;o->g[4].k=.02f*s;
 V zero=VV(0,0,0);
#define D(v) v=W(v,cy,sy,zero)
#define X(v) v=W(v,cy,sy,at)
 X(q.p);D(q.u);D(q.f);D(q.hd);for(int i=0;i<2;i++){X(q.hand[i]);X(q.foot[i]);D(q.fd[i]);D(q.kp[i]);D(q.ep[i]);D(q.hdir[i]);}
 V u=nrm(q.u),r=nrm(cross(u,q.f)),f=cross(r,u);V p=q.p;
#define AT(a,b,c) mad(mad(mad(p,r,(a)*s),u,(b)*s),f,(c)*s)
 int SH=1;float tk=B->fem?.0f:1.f;
 /* torso (shirt) */
 for(int e=-1;e<=1;e+=2){P(o,1,AT(e*.062f,.36f,.012f),AT(e*.055f,.17f,.004f),.098f*g,.078f*g,SHIRT);
  P(o,1,AT(e*.05f,.18f,.004f),AT(e*.062f,.055f,-.004f),.078f*g,.088f*g,SHIRT);
  P(o,1,AT(e*.03f,.445f,-.012f),AT(e*(B->sw-.03f),.445f,-.008f),.062f*g,.058f*g,SHIRT);
  if(B->fem)P(o,1,AT(e*.062f,.335f,.062f),AT(e*.064f,.32f,.066f),.056f*g,.056f*g,SHIRT);else P(o,1,AT(e*.05f,.375f,.052f),AT(e*.11f,.385f,.04f),.056f*g,.050f*g,SHIRT);
  P(o,1,AT(e*.10f,.36f,-.03f),AT(e*.075f,.2f,-.012f),.052f*g,.045f*g,SHIRT);}
 /* pelvis */
 P(o,3,AT(-.05f,.0f,-.005f),AT(.05f,.0f,-.005f),.105f*g,.105f*g,BOT);P(o,3,AT(-.055f,-.03f,-.05f),AT(.055f,-.03f,-.05f),.082f*g,.082f*g,BOT);
 P(o,3,AT(-.05f,.06f,0),AT(.05f,.06f,0),.092f*g,.092f*g,BOT);
 /* neck/head */
 V nb=AT(0,.485f,-.01f),hd=nrm(q.hd);V hu=nrm(mad(add(mul(u,.75f),VV(0,.5f,0)),hd,-dot(add(mul(u,.75f),VV(0,.5f,0)),hd)));V hr=nrm(cross(hu,hd));V hc=mad(mad(nb,hu,.185f*s),hd,.022f*s);
#define HT(a,b,c) mad(mad(mad(hc,hr,(a)*s),hu,(b)*s),hd,(c)*s)
 P(o,2,nb,HT(0,-.06f,-.02f),.056f*g,.050f*g,SKIN);
 P(o,2,HT(0,.022f,-.012f),HT(0,.018f,.012f),.100f*s,.094f*s,SKIN);P(o,2,HT(0,-.03f,.022f),HT(0,-.066f,.040f),.074f*s,.046f*s,SKIN);
 P(o,2,HT(0,.004f,.086f),HT(0,-.018f,.093f),.009f*s,.0135f*s,SKIN);
 for(int e=-1;e<=1;e+=2){P(o,2,HT(e*.097f,.008f,-.004f),HT(e*.099f,-.018f,-.002f),.017f*s,.012f*s,SKIN);}
 o->g[2].k=.022f*s;
 o->hc=hc;o->hr=hr;o->hu=hu;o->hf=hd;o->face=1;o->smile=smile;
 if(B->hair==0){P(o,4,HT(0,.045f,-.022f),HT(0,.05f,-.004f),.098f*s,.092f*s,HAIR);P(o,4,HT(0,.0f,-.05f),HT(0,-.03f,-.045f),.072f*s,.055f*s,HAIR);}
 if(B->hair==1||B->hair==3){P(o,4,HT(0,.038f,-.024f),HT(0,.045f,-.01f),.105f*s,.098f*s,HAIR);P(o,4,HT(0,-.0f,-.05f),HT(0,-.03f,-.045f),.075f*s,.058f*s,HAIR);
  if(B->hair==1){V a=HT(0,.085f,-.115f);V c=add(mad(a,hd,-.09f*s),VV(0,-.05f*s,0)),e=add(mad(a,hd,-.115f*s),VV(0,-.2f*s,0));P(o,4,a,c,.032f*s,.040f*s,HAIR);P(o,4,c,e,.040f*s,.014f*s,HAIR);P(o,4,HT(0,.08f,-.108f),HT(0,.084f,-.114f),.036f*s,.036f*s,ACC);}
  else P(o,4,HT(0,.125f,-.05f),HT(0,.135f,-.055f),.050f*s,.046f*s,HAIR);}
 if(B->hair==2){P(o,4,HT(0,.052f,-.016f),HT(0,.062f,-.008f),.104f*s,.096f*s,ACC);P(o,4,HT(0,.165f,-.01f),HT(0,.175f,-.012f),.034f*s,.034f*s,BONE);o->alb[BONE]=B->acc;
  for(int k=0;k<14;k++){float a=k*6.2832f/14,b2=a+6.2832f/14;P(o,4,HT(sinf(a)*.094f,.038f-.012f*cosf(a)*-1,-.012f+cosf(a)*.094f),HT(sinf(b2)*.094f,.038f+.012f*cosf(b2),-.012f+cosf(b2)*.094f),.0155f*s,.0155f*s,ACC);}}
 /* legs */
 for(int i=0;i<2;i++){float e=i?1:-1;V h=AT(e*B->hip,-.02f,0);V an=q.foot[i];V k=ik(h,&an,.435f*s,.42f*s,q.kp[i]);int lm=B->leg?BOT:SKIN,lg=B->leg?3:0;
  V m1=lerp(h,k,.45f);V td=nrm(sub(k,h)),kf=nrm(mad(q.kp[i],td,-dot(q.kp[i],td)));
  P(o,lg,h,k,.082f*g,.052f*g,lm);P(o,lg,mad(m1,kf,.014f*s),lerp(h,k,.72f),.074f*g,.056f*g,lm);
  if(!B->leg){P(o,3,h,lerp(h,k,.56f),.1f*g,.092f*g,BOT);}
  V sd=nrm(sub(an,k));P(o,lg,k,an,.050f*g,.033f*g,lm);V cb=mad(lerp(k,an,.24f),kf,-.022f*s);P(o,lg,cb,lerp(k,an,.5f),.050f*g,.040f*g,lm);P(o,lg,mad(k,kf,.012f*s),mad(k,sd,.02f),.044f*g,.042f*g,lm);
  P(o,3,lerp(k,an,.78f),an,.041f*g,.039f*g,B->leg?BOT:SOCK);
  V fd=nrm(q.fd[i]);V dn=nrm(mad(VV(0,-1,0),fd,fd.y));if(fabsf(fd.y)>.9f)dn=nrm(cross(fd,r));
  /* foot down vec: away from shin */
  if(dot(dn,sd)<0)dn=mul(dn,-1);
  V hl=mad(mad(an,dn,.036f*s),fd,-.032f*s),to=mad(mad(an,dn,.044f*s),fd,.135f*s);
  P(o,2,hl,to,.043f*s,.034f*s,SHOE);P(o,2,an,mad(mad(an,dn,.026f*s),fd,.06f*s),.044f*s,.038f*s,SHOE);
  P(o,2,mad(hl,dn,.022f*s),mad(to,dn,.012f*s),.032f*s,.030f*s,SOLE);}
 /* arms */
 for(int i=0;i<2;i++){float e=i?1:-1;V a=AT(e*B->sw,.44f,-.005f);V hn=q.hand[i];V el=ik(a,&hn,.285f*s,.262f*s,q.ep[i]);
  V ud=nrm(sub(el,a));int AM=B->sl==2?SHIRT:SKIN;P(o,0,a,mad(a,ud,.03f*s),.060f*g,.058f*g,AM);P(o,0,a,el,.050f*g,.036f*g,AM);P(o,0,lerp(a,el,.38f),lerp(a,el,.68f),.048f*g,.044f*g,AM);
  if(B->sl!=1){P(o,1,a,lerp(a,el,.44f),.066f*g,.062f*g,SHIRT);}else P(o,1,AT(e*(B->sw-.05f),.47f,-.01f),AT(e*(B->sw-.06f),.40f,0),.048f*g,.05f*g,SHIRT);
  P(o,0,el,lerp(el,hn,.3f),.038f*g,.042f*g,AM);P(o,0,lerp(el,hn,.3f),hn,.042f*g,.024f*g,AM);
  P(o,3,lerp(el,hn,.86f),lerp(el,hn,.97f),(B->sl==2?.037f:.0305f)*g,(B->sl==2?.035f:.0295f)*g,B->sl==2?SHIRT:i?ACC:SOCK);
  V fd=nrm(sub(hn,el));float hl=len(q.hdir[i]);V d=hl>.01f?nrm(q.hdir[i]):fd;V side=nrm(cross(d,fabsf(d.y)>.9f?f:VV(0,1,0)));
  V pm=mad(hn,d,.05f*s);
  for(int j=-1;j<=1;j+=2)P(o,2,mad(hn,side,j*.010f*s),mad(pm,side,j*.018f*s),.024f*s,.024f*s,SKIN);
  for(int j=0;j<4;j++){V k0=mad(pm,side,(j-1.5f)*.017f*s);P(o,2,k0,mad(mad(k0,d,.062f*s),side,(j-1.5f)*.005f*s),.0115f*s,.0095f*s,SKIN);}
  P(o,2,mad(hn,side,-e*.02f*s),mad(mad(hn,side,-e*.05f*s),d,.055f*s),.014f*s,.010f*s,SKIN);}
 o->cc=AT(0,.33f,0);o->cr=r;o->cu=u;o->cf=f;o->logo=1;finish(o);}
/* poses */
static Po pbase(Bd*B){Po q;memset(&q,0,sizeof q);float s=B->s;q.p=VV(0,.955f*s,0);q.u=VV(0,1,0);q.f=VV(0,0,1);q.hd=VV(0,0,1);for(int i=0;i<2;i++){float e=i?1:-1;q.hand[i]=VV(e*(B->sw+.075f)*s,.93f*s,.07f);q.foot[i]=VV(e*.12f*s,.088f*s,0);q.fd[i]=VV(e*.25f,0,1);q.kp[i]=VV(e*.25f,0,1);q.ep[i]=VV(e*.5f,0,-1);}return q;}
static Po plerp(Po a,Po b,float t){Po r;float*x=(float*)&a,*y=(float*)&b,*z=(float*)&r;for(int i=0;i<(int)(sizeof(Po)/4);i++)z[i]=mx(x[i],y[i],t);return r;}
static Po psquat(Bd*B,float k){float s=B->s;Po q=pbase(B);float a=.72f*k;q.p=VV(0,mx(.955f,.40f,k)*s,-.20f*k*s);q.u=VV(0,cosf(a),sinf(a));q.f=VV(0,-sinf(a),cosf(a));q.hd=VV(0,.06f*k,1);
 for(int i=0;i<2;i++){float e=i?1:-1;q.foot[i]=VV(e*.19f*s,.088f*s,0);q.fd[i]=VV(e*.42f,0,1);q.kp[i]=VV(e*.55f,0,1);V sh=VV(e*B->sw*s,q.p.y+.44f*s*cosf(a),q.p.z+.44f*s*sinf(a));q.hand[i]=lerp(VV(e*.05f*s,sh.y-.13f*s,sh.z+.27f*s),VV(e*.045f*s,sh.y-.06f*s,sh.z+.40f*s),k);q.ep[i]=VV(e*1.f,-.8f,-.2f);q.hdir[i]=VV(-e*.35f,.55f,.7f);}return q;}
static Po ppush(Bd*B,float k){float s=B->s;Po q=pbase(B);float sh=mx(.555f,.20f,k)*s;V F=VV(0,.10f*s,-1.36f*s),S=VV(0,sh,.02f);V d=nrm(sub(S,F));q.u=d;q.p=mad(S,d,-.44f*s);q.p.y+=.015f*s;q.f=nrm(cross(d,VV(-1,0,0)));if(q.f.y>0)q.f=mul(q.f,-1);
 q.hd=nrm(VV(0,-.55f,1));for(int i=0;i<2;i++){float e=i?1:-1;q.hand[i]=VV(e*.265f*s,.035f,.02f);q.hdir[i]=VV(e*.12f,-.02f,1);q.foot[i]=VV(e*.09f*s,.125f*s,-1.36f*s);q.fd[i]=VV(0,-.93f,.36f);q.kp[i]=VV(0,-1,.0f);q.ep[i]=VV(e*.8f,.3f,-.9f);}return q;}
static Po psit(Bd*B,float k){float s=B->s;Po q=pbase(B);float a=mx(-1.42f,.12f,k);q.p=VV(0,.115f*s,0);q.u=VV(0,cosf(a),sinf(a));q.f=VV(0,-sinf(a),cosf(a));q.hd=VV(0,-sinf(a)*.8f-.05f,cosf(a)+.15f);
 V sc=mad(q.p,q.u,.44f*s);for(int i=0;i<2;i++){float e=i?1:-1;q.foot[i]=VV(e*.13f*s,.088f*s,.60f*s);q.fd[i]=VV(e*.12f,0,1);q.kp[i]=VV(e*.12f,1,.2f);V up=add(sc,VV(e*.2f*s,.06f*s,-.5f*s)),fr=VV(e*.15f*s,.80f*s,.60f*s);V mid=add(sc,VV(e*.22f*s,.5f*s,.05f));q.hand[i]=k<.5f?lerp(up,mid,k*2):lerp(mid,fr,k*2-1);q.ep[i]=VV(e,-.4f,-.1f);q.hdir[i]=k>.6f?VV(0,1,.35f):VV(0,0,0);}return q;}
/* row: k=0 catch, 1 finish */
static Po prow(Bd*B,float leg,float bk,float arm){float s=B->s;Po q=pbase(B);float a=mx(.42f,-.35f,bk);q.p=VV(0,.52f,mx(.42f,-.02f,leg));q.u=VV(0,cosf(a),sinf(a));q.f=VV(0,-sinf(a),cosf(a));q.hd=VV(0,-.03f,1);V sc=mad(q.p,q.u,.44f*s);
 for(int i=0;i<2;i++){float e=i?1:-1;q.foot[i]=VV(e*.11f,.36f,.80f);q.fd[i]=VV(0,.62f,.78f);q.kp[i]=VV(e*.12f,1,.1f);V ex=VV(e*.15f,sc.y-.10f,sc.z+.50f*s),in=mad(mad(q.p,q.u,.27f*s),q.f,.17f*s);in.x=e*.15f;q.hand[i]=lerp(ex,in,arm);q.ep[i]=VV(e*.55f,-.45f,-.8f);q.hdir[i]=VV(-e*.15f,-.25f,1);}return q;}
static Po pdown(Bd*B){float s=B->s;Po q=pbase(B);q.p=VV(0,.42f*s,-.36f*s);float a=1.05f;q.u=VV(0,cosf(a),sinf(a));q.f=VV(0,-sinf(a),cosf(a));q.hd=VV(0,-.2f,1);for(int i=0;i<2;i++){float e=i?1:-1;q.hand[i]=VV(e*.25f*s,.035f,.1f);q.hdir[i]=VV(0,-.02f,1);q.foot[i]=VV(e*.17f*s,.1f*s,-.28f*s);q.fd[i]=VV(e*.2f,-.25f,1);q.kp[i]=VV(e*.7f,.2f,1);q.ep[i]=VV(e,.1f,-.6f);}return q;}
static Po pjump(Bd*B,float h){float s=B->s;Po q=pbase(B);q.p.y+=h;q.u=VV(0,1,-.10f);q.f=VV(0,.10f,1);q.hd=VV(0,.35f,1);for(int i=0;i<2;i++){float e=i?1:-1;q.hand[i]=VV(e*.27f*s,(1.93f)*s+h,-.03f);q.hdir[i]=VV(e*.1f,1,0);q.foot[i]=VV(e*(.10f+.02f*i)*s,.12f*s+h+(i?.10f:.0f)*s*ss(0,.25f,h),-.09f*s-(i?.12f:.0f)*s*ss(0,.25f,h));q.fd[i]=VV(e*.12f,-.75f*ss(0,.2f,h),1);q.kp[i]=VV(e*.15f,.1f,1);q.ep[i]=VV(e,0,.3f);}return q;}
static Po pcheer(Bd*B,float t,int both){float s=B->s;Po q=pbase(B);float j=fabsf(sinf(t*6.f))*.05f;q.p.y+=j-.03f;q.u=VV(0,1,-.05f);q.f=VV(0,.05f,1);q.hd=VV(0,.14f,1);for(int i=0;i<2;i++){float e=i?1:-1;q.foot[i].y+=j*.9f;q.fd[i]=VV(e*.25f,-j*6,1);q.hand[i]=(both||i)?VV(e*(.36f+.05f*sinf(t*7+i))*s,1.80f*s+j,.08f):VV(e*.22f*s,1.05f*s,.12f);q.hdir[i]=(both||i)?VV(e*.25f,1,.1f):VV(-e*.6f,-.2f,.5f);q.ep[i]=VV(e,-.5f,-.1f);}return q;}
static void rower(V at,float yaw,V hl,V hr,float seat,float spin){O*o=&ob[no++];memset(o,0,sizeof*o);float cy=cosf(yaw),sy=sinf(yaw);for(int i=0;i<NG;i++)o->g[i].k=.006f;o->alb[METAL]=VV(.045f,.055f,.085f);o->alb[BONE]=VV(.75f,.72f,.65f);o->alb[ACC]=VV(.24f,.28f,.38f);
#define R3(a,b,c) W(VV(a,b,c),cy,sy,at)
 P(o,0,R3(-.02f,.36f,-.55f),R3(-.02f,.30f,.95f),.022f,.022f,BONE);P(o,0,R3(.02f,.36f,-.55f),R3(.02f,.30f,.95f),.022f,.022f,BONE);
 P(o,0,R3(0,.34f,-.5f),R3(0,.04f,-.55f),.022f,.022f,METAL);P(o,0,R3(-.28f,.03f,-.55f),R3(.28f,.03f,-.55f),.026f,.026f,METAL);
 P(o,0,R3(0,.3f,1.0f),R3(0,.05f,1.12f),.03f,.03f,METAL);P(o,0,R3(-.3f,.03f,1.42f),R3(.3f,.03f,1.42f),.026f,.026f,METAL);P(o,0,R3(0,.05f,1.1f),R3(0,.04f,1.42f),.03f,.03f,METAL);
 P(o,1,R3(-.09f,.395f,seat-.02f),R3(.09f,.395f,seat-.02f),.032f,.032f,METAL);P(o,1,R3(-.08f,.40f,seat+.05f),R3(.08f,.40f,seat+.05f),.028f,.028f,METAL);
 for(int e=-1;e<=1;e+=2)for(int j=0;j<3;j++)P(o,1,R3(e*(.085f+.025f*j),.25f,.80f),R3(e*(.085f+.025f*j),.44f,.95f),.018f,.018f,ACC);
 V c=VV(0,.42f,1.28f);for(int k=0;k<18;k++){float a=k*6.2832f/18,b=a+6.2832f/18;for(int e=-1;e<=1;e+=2)P(o,2,R3(e*.055f,c.y+sinf(a)*.27f,c.z+cosf(a)*.27f),R3(e*.055f,c.y+sinf(b)*.27f,c.z+cosf(b)*.27f),.020f,.020f,METAL);}
 for(int k=0;k<8;k++){float a=k*6.2832f/8+spin;P(o,3,R3(0,c.y,c.z),R3(0,c.y+sinf(a)*.24f,c.z+cosf(a)*.24f),.016f,.034f,k%4?ACC:BONE);}
 P(o,3,R3(-.07f,c.y,c.z),R3(.07f,c.y,c.z),.05f,.05f,BONE);
 P(o,4,R3(0,.62f,1.12f),R3(0,.86f,1.02f),.018f,.018f,METAL);P(o,4,R3(-.08f,.90f,1.0f),R3(.08f,.90f,1.0f),.055f,.055f,METAL);
 V hm=mul(add(hl,hr),.5f);V d=nrm(sub(hr,hl));P(o,4,mad(hl,d,-.09f),mad(hr,d,.09f),.017f,.017f,BONE);P(o,4,hm,R3(0,.56f,1.15f),.006f,.006f,METAL);finish(o);}
static void tree(V at,float s){O*o=&ob[no++];memset(o,0,sizeof*o);o->alb[TREE]=VV(.022f,.048f,.058f);o->alb[HAIR]=VV(.05f,.03f,.02f);for(int i=0;i<NG;i++)o->g[i].k=.03f;P(o,0,at,add(at,VV(0,.5f*s,0)),.09f*s,.08f*s,HAIR);
 for(int i=0;i<5;i++){float y=(.45f+i*.42f)*s,r=(.78f-.145f*i)*s;P(o,1,add(at,VV(0,y+r*.35f,0)),add(at,VV(0,y+.78f*s,0)),r*.62f,.03f*s,TREE);for(int k=0;k<8;k++){float a=k*.785f+i*.4f;P(o,1,add(at,VV(0,y+.30f*s,0)),add(at,VV(cosf(a)*r,y,sinf(a)*r)),.13f*s,.035f*s,TREE);}}finish(o);}
/* ---- scene globals ---- */
static unsigned char atl[2][512][1024];/*0 digits 10x 96w,1 logo*/
void setatl(int i,unsigned char*b){memcpy(atl[i],b,512*1024);}
static float WWg=1080;static V cp,ct,L1,Lc,L2,L2c;static float F,num,hot,T,bri;static V cx,cyy,cz;static int shot;
static int cov;void setcov(int c){cov=c;}
static float BZ=-5.f,BX=0;
#define BW 2.72f
#define BH 1.18f
static float BY=3.05f;
static V bcol(void){return lerp(VV(1.0f,.93f,.80f),VV(1.f,.23f,.055f),hot);}
static V board(float x,float y,float px){/*local -BW..BW*/float cell=2*BW/88;float gx=(x+BW)/cell,gy=(BH-y)/cell;int ix=floorf(gx),iy=floorf(gy);float v=0;int n=(int)(num+.5f);int dg[4]={n/1000%10,n/100%10,n/10%10,n%10};int nd=n>=1000?4:n>=100?3:n>=10?2:1;float cw=19.5f;float x0=44-nd*cw/2;float qx=(ix+.5f-x0)/cw;int k=floorf(qx);
 if(k>=0&&k<nd){float fx=qx-k,fy=(iy+.5f-3.2f)/31.5f;if(fy>=0&&fy<1){int d=dg[4-nd+k];v=atl[0][(int)(fy*200)][(int)(d*100+fx*100)]/255.f;}}
 float dx=gx-ix-.5f,dy=gy-iy-.5f,d=sqrtf(dx*dx+dy*dy);float w=cl(px/cell,.04f,.6f);float dt=px>cell*.9f?.42f:1-ss(.36f-w*.5f,.36f+w*.5f,d);float base=.012f;V c=mul(bcol(),v*2.6f*dt*bri);return add(c,mul(VV(.5f,.62f,1),base*dt));}
static float WWf=1080;
static float dw,sunA=0;static V SD,FG;static int nmat;static float mt_[3][5];
static unsigned char clk[1920*1080];void setclk(unsigned char*b){memcpy(clk,b,sizeof clk);}
static float bld(float az,float e,float WD,int sd,float h0,float h1,float*win){float x=az*WD,cov=0;*win=0;int c0=floorf(x);for(int c=c0-1;c<=c0+1;c++){float r=hsh(c,sd,1),h=h0+(h1-h0)*r*r,hf=.30f+.24f*hsh(c,sd,2),dx=fabsf(x-c-.5f),w=.0005f*WD;float u=(1-ss(hf-w,hf+w,dx))*(1-ss(h-.0005f,h+.0005f,e));
  if(hsh(c,sd,6)>.6f){float q=(1-ss(.06f-w,.06f+w,dx))*(1-ss(h+.011f,h+.012f,e));if(q>u)u=q;}
  if(u>cov){cov=u;if(e<h-.004f&&dx<hf-.05f){float gx=(x-c)*WD*.0f+(az*190),gy=e*170;int ix=floorf(gx),iy=floorf(gy);float fx=gx-ix,fy=gy-iy;*win=(hsh(ix,iy,sd+9)>.70f)*ss(.18f,.26f,fx)*ss(.86f,.78f,fx)*ss(.25f,.35f,fy)*ss(.8f,.7f,fy)*(.4f+.6f*hsh(ix,iy,sd+4));}else *win=0;}}return cov;}
static V sky(V d){float e=d.y,ep=fmaxf(e,0);float az=atan2f(d.x,-d.z);float da=az-sunA;float g=expf(-da*da/.55f);
 V top=lerp(VV(.008f,.013f,.036f),VV(.022f,.046f,.135f),dw),mid=lerp(VV(.026f,.032f,.085f),VV(.135f,.095f,.165f),dw),hor=lerp(VV(.20f,.075f,.065f),VV(.78f,.27f,.085f),dw);
 V c=lerp(top,mid,expf(-ep*2.7f));c=lerp(c,hor,expf(-ep*7.5f)*(.30f+.65f*g));
 float cf=fbm(VV(az*2.6f+4.7f,e*13.f-az*1.2f,3))+.25f*fbm(VV(az*9,e*46,8));float cc=ss(.50f,.78f,cf)*ss(.05f,.16f,e)*(1-ss(.42f,.75f,e));V ccol=lerp(VV(.075f,.04f,.065f),VV(.80f,.26f,.13f),dw*(.35f+.65f*g));c=lerp(c,ccol,cc*.62f);
 if(dw<.5f&&e>.12f){float sx=az*230,sy=e*230;int ix=floorf(sx),iy=floorf(sy);float h=hsh(ix,iy,7);if(h>.990f){float q=hypotf(sx-ix-.5f,sy-iy-.5f);c=add(c,mul(VV(.7f,.8f,1),(1-ss(.05f,.3f,q))*(h-.987f)*22*(1-2*dw)*ss(.12f,.4f,e)));}}
 float an=acosf(cl(dot(d,SD),-1,1));float sv=ss(-.07f,.05f,SD.y);c=add(c,mul(VV(1.0f,.36f,.10f),expf(-an*8.f)*sv));c=add(c,mul(VV(13,7.f,2.7f),1-ss(.0475f,.0490f,an)));
 float r1=.045f+.16f*fbm(VV(az*3.1f+9.3f,1,0))+.012f*ns(VV(az*30,3,0));c=lerp(c,lerp(VV(.050f,.040f,.075f),VV(.36f,.15f,.11f),dw*(.5f+.5f*g)),(1-ss(r1-.0006f,r1+.0006f,e))*.9f);
 float w;float a=bld(az,e,24,31,.028f,.125f,&w);V b1=lerp(VV(.022f,.024f,.052f),VV(.155f,.075f,.080f),dw);b1=add(b1,mul(VV(1.0f,.62f,.28f),w*.55f*(1-.85f*dw)));c=lerp(c,b1,a);
 a=bld(az+.013f,e,11.5f,57,-.02f,.105f,&w);b1=lerp(VV(.010f,.012f,.028f),VV(.055f,.034f,.050f),dw);b1=add(b1,mul(VV(1.1f,.66f,.30f),w*.9f*(1-.8f*dw)));c=lerp(c,b1,a);
 return c;}
static V wallc(float u,float y,float side){float st=fbm(VV(u*2.3f,y*1.2f,side)),dr=fbm(VV(u*11,y*.9f,side+4));V al=mul(VV(.17f,.165f,.17f),.55f+.6f*st+.25f*dr);if(y>.80f)al=VV(.30f,.29f,.28f);V am=lerp(VV(.07f,.085f,.15f),VV(.26f,.19f,.21f),dw);V c=had(al,am);if(y>.80f)c=add(c,mul(VV(1.f,.42f,.15f),.55f*dw));return mul(c,mx(.45f,1,ss(0,.35f,y)));}
static V railc(float y,float dd){V c=lerp(VV(.012f,.015f,.028f),VV(.05f,.035f,.04f),dw);if(y>1.135f)c=add(c,mul(VV(1.f,.45f,.18f),.9f*dw));return c;}
static float BXW=-5.2f;
static int fence(float u,float y,float side,V*o){if(y<.84f){*o=wallc(u,y,side);return 1;}if((y>1.10f&&y<1.15f)||(y>.955f&&y<.975f)){*o=railc(y,0);return 1;}float m=u/1.15f;m=fabsf(m-floorf(m+.5f))*1.15f;if(m<.022f&&y<1.12f){*o=railc(y,0);return 1;}return 0;}
static V envp(V ro,V rd,float*t,int*bd2,float pf){*bd2=0;float tb=(BZ-ro.z)/rd.z;V o;int hit=0;float best=*t;
 if(rd.z<0&&tb>0&&tb<best){float x=ro.x+rd.x*tb,y=ro.y+rd.y*tb;if(y>0&&x>BXW-.05f&&fence(x,y,0,&o)){hit=1;best=tb;}}
 if(rd.x<0){float tx=(BXW-ro.x)/rd.x;if(tx>0&&tx<best){float z=ro.z+rd.z*tx,y=ro.y+rd.y*tx;V o2;if(y>0&&z>BZ&&fence(z,y,9,&o2)){hit=1;best=tx;o=o2;}}}
 if(hit){*t=best;*bd2=1;return lerp(o,FG,.10f);}
 return sky(rd);}
static float CKA=0;
static V clock_(V c,V rd){if(CKA<=0)return c;float z=dot(rd,cz);if(z<=0)return c;float S_=WWf/1080.f;float x=(WWf*.5f+dot(rd,cx)/z*F*S_)/S_,y=(960*S_-dot(rd,cyy)/z*F*S_)/S_;x-=.5f;y-=.5f;int X=floorf(x),Y=floorf(y);if(X<0||Y<0||X>1078||Y>1918)return c;float fx=x-X,fy=y-Y;float v=mx(mx(clk[Y*1080+X],clk[Y*1080+X+1],fx),mx(clk[Y*1080+1080+X],clk[Y*1080+1081+X],fx),fy)/255.f;return lerp(c,VV(1.75f,1.58f,1.35f),v*CKA);}
static V env(V a,V b,float*t,int*c){return envp(a,b,t,c,1);}
static V shade(V p,V n,V v,V alb,float ro,float f0,float sh,float a,float sss){V c=VV(0,0,0);float nv=fmaxf(dot(n,v),.02f);
 V Ls[2]={L1,L2};V Cs[2]={mul(Lc,sh),mul(L2c,.35f+.65f*a)};
 for(int i=0;i<2;i++){float nl=dot(n,Ls[i]);V w=VV(cl((nl+sss)/(1+sss),0,1),cl((nl+sss*.35f)/(1+sss*.35f),0,1),cl((nl+sss*.2f)/(1+sss*.2f),0,1));c=add(c,had(had(alb,w),Cs[i]));if(nl>0){V h=nrm(add(Ls[i],v));float nh=fmaxf(dot(n,h),0),al=ro*ro,q=nh*nh*(al*al-1)+1,Dg=al*al/(3.1416f*q*q),k=(ro+1)*(ro+1)/8,Gg=1/((nl*(1-k)+k)*(nv*(1-k)+k)*4);float fr=f0+(1-f0)*powf(1-fmaxf(dot(h,v),0),5);c=add(c,mul(Cs[i],fminf(Dg*Gg*fr,6)*nl));}}
 V up=lerp(VV(.08f,.105f,.21f),VV(.21f,.19f,.27f),dw),dn=lerp(VV(.032f,.034f,.05f),VV(.12f,.08f,.065f),dw);V am=lerp(dn,up,n.y*.5f+.5f);c=add(c,mul(had(alb,am),a*1.5f));
 float bk=cl(dot(n,VV(SD.x,0,SD.z))*.5f+.5f,0,1);float fr=powf(1-nv,3.5f)*a;c=add(c,mul(lerp(VV(.15f,.17f,.32f),VV(1.5f,.62f,.25f),dw*bk),fr*(.25f+.75f*bk)*.75f));return c;}
static V hitcol(V ro,V rd,float t,int oi,int m,int low){O*o=&ob[oi];V p=mad(ro,rd,t);O c;cullpt(o,p,&c,.03f);float e=.0012f+.0003f*t;V n=VV(0,0,0);static const float k[4][3]={{1,-1,-1},{-1,-1,1},{-1,1,-1},{1,1,1}};for(int i=0;i<4;i++){V q=VV(k[i][0],k[i][1],k[i][2]);n=mad(n,q,od(&c,mad(p,q,e),0));}n=nrm(n);
 V al=o->alb[m];float rg=.55f,f0=.04f,sss=0;V v=mul(rd,-1);
 if(m==SKIN){rg=.42f;sss=.38f;V h=sub(p,o->hc);if(o->face&&dot(h,h)<.024f){float x=dot(h,o->hr),y=dot(h,o->hu),z=dot(h,o->hf);if(z>.03f){float ax=fabsf(x);float ey=hypotf((ax-.0365f)/.0100f,(y-.010f)/.0135f);if(o->smile>.5f)ey=hypotf((ax-.0365f)/.016f,(y-.012f-.006f*(1-powf((ax-.0365f)/.016f,2)))/.0045f);if(ey<1.15f){al=lerp(VV(.008f,.007f,.008f),al,ss(.85f,1.15f,ey));rg=.15f;}
   float by=y-.043f+.25f*fabsf(ax-.036f)-(o->smile>.5f?.004f:-.02f*(ax-.036f)*8);if(fabsf(by)<.0055f&&fabsf(ax-.037f)<.019f)al=mul(al,.12f);
   float my=y+.050f-(o->smile>.5f?x*x*14.f:x*x*7);if(o->smile>.5f){if(my>-.002f&&y<-.032f&&ax<.03f){al=y>-.041f?VV(.75f,.72f,.68f):VV(.07f,.012f,.012f);}}else if(fabsf(my)<.0035f&&ax<.02f)al=mul(al,.3f);
   float ck=hypotf(ax-.055f,y+.018f);al=lerp(al,had(al,VV(1.25f,.8f,.75f)),(1-ss(.0f,.03f,ck))*.5f);}}}
 else if(m==SHIRT||m==BOT){rg=.8f;V q=mul(p,24);V b=VV(ns(q)-.5f,ns(add(q,VV(9,3,1)))-.5f,ns(add(q,VV(4,7,8)))-.5f);n=nrm(mad(n,b,.16f));
  if(m==SHIRT&&o->logo){V d=sub(p,o->cc);float x=dot(d,o->cr),y=dot(d,o->cu),z=dot(d,o->cf);float sg=z>0?1:-1;float w=z>0?.085f:.135f,yy=z>0?y-.055f:y-.045f;float fx=(x*sg/w)*.5f+.5f,fy=.5f-yy/(w*.5f)*.5f;if(fabsf(z)>.03f&&fx>0&&fx<1&&fy>0&&fy<1){float tv=atl[1][(int)(fy*511)][(int)(fx*1023)]/255.f;V lc=al.y>.3f?VV(.02f,.026f,.05f):VV(.82f,.78f,.7f);al=lerp(al,lc,tv);}}}
 else if(m==HAIR){rg=.45f;V d=mul(p,90);n=nrm(mad(n,VV(ns(VV(d.x,d.y*.2f,d.z))-.5f,0,ns(VV(d.z,d.y*.2f,d.x))-.5f),.35f));}
 else if(m==METAL||m==BONE)rg=.3f,f0=.08f;
 else if(m==TREE){rg=.9f;V q=mul(p,16);n=nrm(mad(n,VV(ns(q)-.5f,ns(add(q,VV(5,5,5)))-.5f,ns(add(q,VV(2,9,4)))-.5f),1.1f));float sn=ss(.35f,.62f,n.y*.75f+.45f*(fbm(mul(p,7))-.3f));al=lerp(al,VV(.62f,.70f,.85f),sn);}
 else if(m==ACC||m==SOCK){rg=.85f;}
 float a=low?.75f:ao(p,n);float nl=dot(n,L1);float sh=(nl>-.35f&&!low)?shad(mad(p,n,.006f),L1,9):(low?.6f:0);return shade(p,n,v,al,rg,f0,sh,a,sss);}
static V trc(V ro,V rd,float*dep,int*id);
static V flr(V ro,V rd,float t,int*id){V p=mad(ro,rd,t);float fb=fbm(VV(p.x*.8f+3,0,p.z*.8f)),fi=fbm(VV(p.x*9,3,p.z*9)),ff=fbm(VV(p.x*3,7,p.z*3));float px=t/F;
 float pu=ss(.50f,.54f,fb+.10f*(ff-.45f));/*puddle*/
 float wr=ss(.50f,.62f,fbm(VV(p.x*2.2f+8,5,p.z*2.2f))+.25f*(fi-.45f));V al=mul(VV(.030f,.082f,.064f),.75f+.55f*fi);al=lerp(al,VV(.115f,.115f,.12f),wr*.55f);
 float gx=p.x/2.4f;gx=fabsf(gx-floorf(gx+.5f))*2.4f;float seam=1-ss(.006f,.012f+px,gx);al=mul(al,1-.45f*seam);
 int mat=0;for(int i=0;i<nmat;i++){float c=cosf(mt_[i][4]),s=sinf(mt_[i][4]),dx=p.x-mt_[i][0],dz=p.z-mt_[i][1];float u=fabsf(dx*c-dz*s)-mt_[i][2],w=fabsf(dx*s+dz*c)-mt_[i][3];float q=fmaxf(u,w);if(q<0){mat=1;al=q>-.03f?VV(.46f,.115f,.045f):mul(VV(.040f,.048f,.085f),.9f+.2f*fi);}else al=mul(al,mx(.35f,1,ss(0,.05f,q)));}
 if(mat)pu=0;al=mul(al,1-.55f*pu);float bm=(1-pu)*(mat?.10f:.16f);
 V n=nrm(VV((ns(VV(p.x*30,1,p.z*30))-.5f)*bm+(fi-.45f)*.05f*(1-pu),1,(ns(VV(p.x*30,9,p.z*30))-.5f)*bm));
 float a=ao(p,VV(0,1,0)),sh=shad(mad(p,VV(0,1,0),.003f),L1,9);V c=shade(p,n,mul(rd,-1),al,mx(mat?.85f:.62f,.3f,pu),.03f,sh,a,0);
 float nv=fmaxf(-dot(n,rd),0);float fr=(.03f+.80f*powf(1-nv,4.f))*(mat?.25f:mx(.55f,1.15f,pu));if(fr>.015f){V rc=VV(0,0,0);int cxx=floorf(p.x*420),czz=floorf(p.z*420);float rg=mx(1,.10f,pu);for(int k=0;k<4;k++){V n2=nrm(add(n,VV((hsh(cxx,k,czz)-.5f)*.06f*rg,0,(hsh(czz,k+9,cxx)-.5f)*.16f*rg)));V rf=mad(rd,n2,-2*dot(rd,n2));if(rf.y<.02f)rf.y=.02f;rf=nrm(rf);float tt=60;int oi,m;V q=mad(p,VV(0,1,0),.004f);tt=trace(q,rf,60,&oi,&m,1);V r1;if(oi>=0)r1=hitcol(q,rf,tt,oi,m,1);else{int b;r1=envp(q,rf,&tt,&b,14.f);r1.x=fminf(r1.x,1.9f);r1.y=fminf(r1.y,1.0f);r1.z=fminf(r1.z,.5f);}rc=add(rc,mul(r1,.25f));}c=add(c,mul(rc,fr*(.35f+.65f*a)));}
 float fg=1-expf(-fmaxf(t-5,0)*.03f);*id=1000+mat+2*(pu>.5f);return lerp(c,FG,fg);}
static V trc(V ro,V rd,float*dep,int*id){float tm=80;int oi=-1,m=0;float tf=rd.y<-1e-5f?-ro.y/rd.y:1e9;if(tf<tm)tm=tf;tm=trace(ro,rd,tm,&oi,&m,0);float tb=tm;int b=0;V bg=VV(0,0,0);bg=env(ro,rd,&tb,&b);if(b){*dep=tb;*id=2000;return bg;}
 if(oi>=0){*dep=tm;*id=oi*20+m;V c=hitcol(ro,rd,tm,oi,m,0);float fg=1-expf(-fmaxf(tm-6,0)*.03f);return lerp(c,FG,fg);}
 if(tf<80){*dep=tf;return flr(ro,rd,tf,id);}*dep=1e3;*id=3000;return clock_(bg,rd);}
/* ---- shots ---- */
static float ez(float t){t=cl(t,0,1);return t*t*t*(t*(t*6-15)+10);}static float eo(float t){t=1-cl(t,0,1);return 1-t*t*t;}
static float cyc(float t,float per){float k=t/per;k-=floorf(k);return .5f-.5f*cosf(k*6.28318f);}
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
static float*hdr,*dpt;static int*idb;static int WW,HH;static float S;
static V ray(float x,float y){return nrm(add(add(mul(cx,(x-WW*.5f)/(F*S)),mul(cyy,(HH*.5f-y)/(F*S))),cz));}
static int proj(V p,float*x,float*y,float*z){V d=sub(p,cp);*z=dot(d,cz);if(*z<.15f)return 0;*x=WW*.5f+dot(d,cx)/ *z*F*S;*y=HH*.5f-dot(d,cyy)/ *z*F*S;return 1;}
static void sprite(V p,float rad,float blur,V col,float al,int additive){float x,y,z;if(!proj(p,&x,&y,&z))return;float r=rad/z*F*S+blur*S;float rr=r+1;int x0=x-rr,x1=x+rr+1,y0=y-rr,y1=y+rr+1;if(x1<0||y1<0||x0>=WW||y0>=HH)return;if(x0<0)x0=0;if(y0<0)y0=0;if(x1>=WW)x1=WW-1;if(y1>=HH)y1=HH-1;float dist=len(sub(p,cp));
 for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){int q=j*WW+i;if(dpt[q]<dist)continue;float d=hypotf(i+.5f-x,j+.5f-y);float a;if(additive==3){float an=atan2f(i+.5f-x,-(j+.5f-y));float w=6.28318f/5;an=fabsf(an-w*floorf(an/w+.5f));float rr2=r*.42f/(cosf(an)*.42f+sinf(an)*(1-.42f*cosf(w*.5f))/sinf(w*.5f));a=1-ss(rr2-1.f,rr2+.6f,d);}else if(additive==2){a=d/r;a=a<1?(1-a)*(1-a):0;}else a=1-ss(r-1.2f-blur*.25f*S,r+.6f,d);a*=al;if(a<=0)continue;for(int c=0;c<3;c++){float v=(&col.x)[c];float*h=&hdr[q*3+c];*h=additive==2||additive==1?*h+v*a:mx(*h,v,a);}}}
static void lightstr(V a,V b,float sag,int n,int seed){V pr=a;for(int i=1;i<=60;i++){float u=i/60.f;V p=lerp(a,b,u);p.y-=sag*4*u*(1-u);/*wire*/float x0,y0,z0,x1,y1,z1;if(proj(pr,&x0,&y0,&z0)&&proj(p,&x1,&y1,&z1)){int m=fmaxf(fabsf(x1-x0),fabsf(y1-y0))+1;if(m<3000)for(int k=0;k<m;k++){float q=(float)k/m;int X=mx(x0,x1,q),Y=mx(y0,y1,q);if(X>=0&&Y>=0&&X<WW&&Y<HH-1&&dpt[Y*WW+X]>z0)for(int c=0;c<3;c++){hdr[(Y*WW+X)*3+c]=hdr[(Y*WW+X)*3+c]*.4f+.004f;}}}pr=p;}
 for(int i=0;i<n;i++){float u=(i+.5f)/n;V p=lerp(a,b,u);p.y-=sag*4*u*(1-u)+.07f;float tw=.72f+.28f*sinf(T*3.2f+hsh(i,seed,3)*40);V c=lerp(VV(1.f,.86f,.62f),VV(1.f,.36f,.12f),hot*(.35f+.65f*(i&1)));sprite(p,.036f,.6f,mul(c,3.4f*tw),1,0);sprite(p,.30f,0,mul(c,.34f*tw),1,2);}}
void render(float t,int w,int h,unsigned char*out){WWg=w;WW=w;HH=h;S=h/1920.f;setup(t);int N=w*h;hdr=malloc(N*12);dpt=malloc(N*4);idb=malloc(N*4);
#pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){int q=y*w+x;V c=trc(cp,ray(x+.5f,y+.5f),&dpt[q],&idb[q]);hdr[q*3]=c.x;hdr[q*3+1]=c.y;hdr[q*3+2]=c.z;}
 float*h2=malloc(N*12);memcpy(h2,hdr,N*12);
#pragma omp parallel for schedule(dynamic,4)
 for(int y=1;y<h-1;y++)for(int x=1;x<w-1;x++){int q=y*w+x;int e=0;int nb[4]={q-1,q+1,q-w,q+w};float l0=hdr[q*3+1];for(int k=0;k<4;k++){if(idb[nb[k]]!=idb[q]||fabsf(dpt[nb[k]]-dpt[q])>.03f*dpt[q]+.01f&&idb[q]<1000)e=1;float l1=hdr[nb[k]*3+1];if(idb[q]<1000&&fabsf(l1-l0)>.10f*(l1+l0)+.03f)e=1;}if(!e)continue;static const float o[4][2]={{.125f,.625f},{.375f,.125f},{.625f,.875f},{.875f,.375f}};V s=VV(0,0,0);for(int k=0;k<4;k++){float d;int i;V c=trc(cp,ray(x+o[k][0],y+o[k][1]),&d,&i);/*tone-weighted*/float lw=1/(1+fmaxf(c.x,fmaxf(c.y,c.z)));s=add(s,mul(c,lw));}s=mul(s,.25f);float lw=1/fmaxf(1-fmaxf(s.x,fmaxf(s.y,s.z)),.02f);h2[q*3]=s.x*lw;h2[q*3+1]=s.y*lw;h2[q*3+2]=s.z*lw;}
 free(hdr);hdr=h2;
 /* breath */
 for(int i=0;i<nm;i++)for(int k=0;k<7;k++){float ph=T*1.6f+i*.4f+k*.05f;float a=ph-floorf(ph);V f=ob[i].hf;V p=add(mad(mouth[i],f,a*.32f),VV(.02f*sinf(k*3.f),a*.10f+.012f*(k%3),0));sprite(p,.03f+.12f*a,0,lerp(VV(.4f,.5f,.75f),VV(1.3f,.75f,.45f),dw),.10f*(1-a)*ss(0,.15f,a),2);}
 /* golden dust */
 for(int i=0;i<260;i++){float a=hsh(i,1,5),b=hsh(i,2,5),c=hsh(i,3,5);V p=VV((a-.5f)*7+.25f*sinf(T*.5f+i),.1f+c*3.4f+.12f*sinf(T*.7f+i*2),mx(3.6f,-4.2f,b));p.x+=.12f*T;float dz=len(sub(p,cp));if(dz<.7f)continue;float bl=fabsf(1/dz-1/5.f)*8;float al=.55f*dw/(1+bl*bl*.05f);sprite(p,.004f+.004f*hsh(i,9,5),bl,VV(1.9f,.95f,.42f),al*(.4f+.6f*fabsf(sinf(T*1.4f+i))),0);}
 if(burstT>=0)for(int i=0;i<150;i++){float a=hsh(i,1,8)*6.283f,v=.5f+1.9f*hsh(i,2,8),u=(hsh(i,3,8)-.35f)*2.6f;float b=burstT;float dr=(1-expf(-b*3))/3;V p=VV(burstP.x+cosf(a)*v*dr*1.5f,burstP.y+u*dr*1.5f-1.3f*b*b,burstP.z+sinf(a)*v*dr);sprite(p,.006f+.011f*hsh(i,4,8),.6f,i%3?VV(2.6f,1.7f,.85f):VV(3.f,.75f,.2f),1-ss(.45f,1.2f,b),0);}
 if(burstT>=0&&burstT<.3f)sprite(burstP,.25f+1.3f*burstT,0,VV(2.4f,1.2f,.5f),(1-burstT/.3f)*.9f,2);
 /* bloom */
 int bw=w/4,bh=h/4;float*b0=calloc(bw*bh*3,4),*tmp=malloc(bw*bh*12);for(int y=0;y<bh*4;y++)for(int x=0;x<bw*4;x++)for(int c=0;c<3;c++){float v=hdr[(y*w+x)*3+c];b0[((y/4)*bw+x/4)*3+c]+=fminf(v,6)/16;}
 float*bl=calloc(bw*bh*3,4);float sg[3]={3,11,34},wt[3]={.10f,.075f,.06f};for(int k=0;k<3;k++){float*src=malloc(bw*bh*12);for(int i=0;i<bw*bh*3;i++)src[i]=k==0?fmaxf(b0[i]-.5f,0):fmaxf(b0[i]-.25f,0);int R=sg[k]*S*2.6f+1;float s2=sg[k]*S;float kr[256],su=0;for(int i=-R;i<=R;i++){kr[i+R]=expf(-i*i/(2*s2*s2));su+=kr[i+R];}
 #pragma omp parallel for
  for(int y=0;y<bh;y++)for(int x=0;x<bw;x++){float a[3]={0,0,0};for(int i=-R;i<=R;i++){int X=x+i;if(X<0||X>=bw)continue;for(int c=0;c<3;c++)a[c]+=src[(y*bw+X)*3+c]*kr[i+R];}for(int c=0;c<3;c++)tmp[(y*bw+x)*3+c]=a[c]/su;}
 #pragma omp parallel for
  for(int y=0;y<bh;y++)for(int x=0;x<bw;x++){float a[3]={0,0,0};for(int i=-R;i<=R;i++){int Y=y+i;if(Y<0||Y>=bh)continue;for(int c=0;c<3;c++)a[c]+=tmp[(Y*bw+x)*3+c]*kr[i+R];}for(int c=0;c<3;c++)bl[(y*bw+x)*3+c]+=a[c]/su*wt[k]*(k==0?2.2f:k==1?1.5f:1.1f);}free(src);}
 int fr=t*30+.5f;
 #pragma omp parallel for
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){int q=y*w+x;float bx=(x+.5f)/4-.5f,by=(y+.5f)/4-.5f;int X=cl(bx,0,bw-2),Y=cl(by,0,bh-2);float fx=cl(bx-X,0,1),fy=cl(by-Y,0,1);float vx=(x-w*.5f)/w,vy=(y-h*.5f)/h;float vg=1-.55f*ss(.25f,.95f,vx*vx*1.2f+vy*vy*1.5f+.1f);float gr=(hsh(x,y,fr)-.5f)*.022f;
  for(int c=0;c<3;c++){float b=mx(mx(bl[(Y*bw+X)*3+c],bl[(Y*bw+X+1)*3+c],fx),mx(bl[((Y+1)*bw+X)*3+c],bl[((Y+1)*bw+X+1)*3+c],fx),fy);float v=(hdr[q*3+c]+b)*vg*1.12f;v=v*v/(v+.018f);v=v*(2.51f*v+.03f)/(v*(2.43f*v+.59f)+.14f);v=powf(cl(v,0,1),1/2.2f)+gr;out[q*3+2-c]=cl(v,0,1)*255+.5f;}}
 free(hdr);free(dpt);free(idb);free(b0);free(bl);free(tmp);}
