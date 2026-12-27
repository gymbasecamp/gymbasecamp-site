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
 {1.02f,1.16f,.200f,.092f,0,0,0,0,{.50f,.29f,.19f},{.80f,.76f,.68f},{.030f,.038f,.065f},{.75f,.72f,.66f},{.022f,.017f,.015f},{.06f,.075f,.12f}},
 {.945f,.86f,.152f,.098f,1,1,1,1,{.62f,.39f,.27f},{.055f,.075f,.14f},{.055f,.075f,.14f},{.80f,.77f,.70f},{.055f,.028f,.017f},{.8f,.76f,.68f}},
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
  V ud=nrm(sub(el,a));P(o,0,a,mad(a,ud,.03f*s),.060f*g,.058f*g,SKIN);P(o,0,a,el,.050f*g,.036f*g,SKIN);P(o,0,lerp(a,el,.38f),lerp(a,el,.68f),.048f*g,.044f*g,SKIN);
  if(B->sl==0){P(o,1,a,lerp(a,el,.44f),.066f*g,.062f*g,SHIRT);}else P(o,1,AT(e*(B->sw-.05f),.47f,-.01f),AT(e*(B->sw-.06f),.40f,0),.048f*g,.05f*g,SHIRT);
  P(o,0,el,lerp(el,hn,.3f),.038f*g,.042f*g,SKIN);P(o,0,lerp(el,hn,.3f),hn,.042f*g,.024f*g,SKIN);
  P(o,3,lerp(el,hn,.86f),lerp(el,hn,.97f),.0305f*g,.0295f*g,i?ACC:SOCK);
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
static V cp,ct,L1,Lc,L2,L2c;static float F,num,hot,T,bri;static V cx,cyy,cz;static int shot;
static int cov;void setcov(int c){cov=c;}
static float BZ=-5.f,BX=0;
#define BW 2.72f
#define BH 1.18f
static float BY=3.05f;
static V bcol(void){return lerp(VV(1.0f,.93f,.80f),VV(1.f,.23f,.055f),hot);}
static V board(float x,float y,float px){/*local -BW..BW*/float cell=2*BW/88;float gx=(x+BW)/cell,gy=(BH-y)/cell;int ix=floorf(gx),iy=floorf(gy);float v=0;int n=(int)(num+.5f);int dg[4]={n/1000%10,n/100%10,n/10%10,n%10};int nd=n>=1000?4:n>=100?3:n>=10?2:1;float cw=19.5f;float x0=44-nd*cw/2;float qx=(ix+.5f-x0)/cw;int k=floorf(qx);
 if(k>=0&&k<nd){float fx=qx-k,fy=(iy+.5f-3.2f)/31.5f;if(fy>=0&&fy<1){int d=dg[4-nd+k];v=atl[0][(int)(fy*200)][(int)(d*100+fx*100)]/255.f;}}
 float dx=gx-ix-.5f,dy=gy-iy-.5f,d=sqrtf(dx*dx+dy*dy);float w=cl(px/cell,.04f,.6f);float dt=px>cell*.9f?.42f:1-ss(.36f-w*.5f,.36f+w*.5f,d);float base=.012f;V c=mul(bcol(),v*2.6f*dt*bri);return add(c,mul(VV(.5f,.62f,1),base*dt));}
static V sky(V d){float e=d.y;V c=lerp(VV(.016f,.026f,.056f),VV(.0018f,.0032f,.0095f),ss(-.02f,.75f,e));float az=atan2f(d.x,-d.z);
 float g=expf(-powf(fabsf(az)/.7f,2))*expf(-fabsf(e-.05f)*5);c=add(c,mul(lerp(VV(.05f,.065f,.11f),VV(.13f,.045f,.03f),hot),g));
 float sx=az*230,sy=e*230;int ix=floorf(sx),iy=floorf(sy);float h=hsh(ix,iy,7);if(h>.988f&&e>.2f){float q=hypotf(sx-ix-.5f,sy-iy-.5f);c=add(c,mul(VV(.7f,.8f,1),(1-ss(.05f,.3f,q))*(h-.985f)*22));}
 float r1=.13f+.30f*fbm(VV(az*2.6f+9.3f,1,0))+.03f*ns(VV(az*30,3,0));float r2=.02f+.16f*fbm(VV(az*4.f+2,5,0))+.012f*ns(VV(az*60,3,0));
 if(e<r1){float sn=fbm(VV(az*22,e*30,2)),dd=r1-e;V m=lerp(VV(.017f,.025f,.05f),VV(.040f,.053f,.09f),ss(.48f,.62f,sn+.10f-dd*1.0f));c=lerp(m,c,.12f+.35f*ss(.3f,-.02f,e));}
 if(e<r2){c=VV(.0065f,.010f,.022f);}
 return c;}
static V envp(V ro,V rd,float*t,int*bd2,float pf){/*background incl. board*/*bd2=0;float tb=(BZ-ro.z)/rd.z;if(tb>0&&tb<*t){float x=ro.x+rd.x*tb-BX,y=ro.y+rd.y*tb-BY;if(fabsf(x)<BW+.13f&&fabsf(y)<BH+.13f){*t=tb;*bd2=1;if(fabsf(x)<BW&&fabsf(y)<BH)return add(board(x,y,tb/F*pf),VV(.004f,.005f,.009f));float ed=fmaxf(fabsf(x)-BW,fabsf(y)-BH);return ed<.02f?mul(bcol(),.10f*bri):(y>BH+.05f?VV(.3f,.34f,.42f):VV(.022f,.028f,.045f));}
  if((fabsf(fabsf(x)-1.9f)<.07f)&&y<-BH&&ro.y+rd.y*tb>0){*t=tb;*bd2=1;return VV(.016f,.02f,.034f);}}
 return sky(rd);}
static V env(V a,V b,float*t,int*c){return envp(a,b,t,c,1);}
static V shade(V p,V n,V v,V alb,float ro,float f0,float sh,float a,float sss){V c=VV(0,0,0);float nv=fmaxf(dot(n,v),.02f);
 V bl=nrm(sub(VV(cl(p.x,BX-2,BX+2),BY,BZ),p));float bd=len(sub(VV(mx(BX,p.x,.4f),BY,fmaxf(BZ,-5.5f)),p));V bc=mul(bcol(),bri*(hot>0?1.f+hot*1.1f:1.f)*26.f/(bd*bd+6));
 V Ls[3]={L1,L2,bl};V Cs[3]={mul(Lc,sh),mul(L2c,.35f+.65f*a),mul(bc,.3f+.7f*a)};
 for(int i=0;i<3;i++){float nl=dot(n,Ls[i]);V w=VV(cl((nl+sss)/(1+sss),0,1),cl((nl+sss*.35f)/(1+sss*.35f),0,1),cl((nl+sss*.2f)/(1+sss*.2f),0,1));V d=had(had(alb,w),Cs[i]);c=add(c,d);if(nl>0){V h=nrm(add(Ls[i],v));float nh=fmaxf(dot(n,h),0),al=ro*ro,q=nh*nh*(al*al-1)+1,Dg=al*al/(3.1416f*q*q),k=(ro+1)*(ro+1)/8,Gg=1/((nl*(1-k)+k)*(nv*(1-k)+k)*4);float fr=f0+(1-f0)*powf(1-fmaxf(dot(h,v),0),5);c=add(c,mul(Cs[i],fminf(Dg*Gg*fr,6)*nl));}}
 V am=lerp(VV(.030f,.032f,.045f),VV(.075f,.10f,.19f),n.y*.5f+.5f);c=add(c,mul(had(alb,am),a*1.5f));float fr=powf(1-nv,4)*.5f*a;c=add(c,mul(VV(.16f,.21f,.36f),fr*(.4f+.6f*(n.y*.5f+.5f))));return c;}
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
static V flr(V ro,V rd,float t,int*id){V p=mad(ro,rd,t);float r=hypotf(p.x*.9f,p.z*.8f);float fb=fbm(VV(p.x*1.6f,0,p.z*1.6f)),fi=fbm(VV(p.x*9,3,p.z*9));float sn=ss(.50f,.72f,(fb-.45f)*1.0f+(fi-.45f)*.4f+ss(1.6f,4.2f,r)*.75f+.02f);
 float gx=p.x-floorf(p.x),gz=p.z-floorf(p.z);float se=fminf(fminf(gx,1-gx),fminf(gz,1-gz));float px=t/F;float seam=1-ss(.004f,.010f+px,se);
 V al=mul(VV(.013f,.016f,.027f),.75f+.6f*fi);al=mul(al,1-.6f*seam);float spk=hsh(floorf(p.x*260),0,floorf(p.z*260));if(spk>.9965f&&t<6)al=add(al,mul(VV(.14f,.16f,.2f),1-ss(2,6,t)));
 al=lerp(al,VV(.40f,.47f,.62f),sn);V n=nrm(VV((fi-.45f)*.035f+(ns(VV(p.x*26,1,p.z*26))-.5f)*(.012f+.16f*sn),1,(fbm(VV(p.x*5,9,p.z*5))-.45f)*.05f+(ns(VV(p.x*26,9,p.z*26))-.5f)*(.012f+.16f*sn)));
 float a=ao(p,VV(0,1,0)),sh=shad(mad(p,VV(0,1,0),.003f),L1,7);V c=shade(p,n,mul(rd,-1),al,mx(.78f,.9f,sn),.02f,sh,a,0);
 c=mul(c,mx(.42f,.72f,sn));float nv=fmaxf(-dot(n,rd),0);float fr=(.05f+.75f*powf(1-nv,3.5f))*(1-.88f*sn)*(1-seam*.5f);if(fr>.02f){V rc=VV(0,0,0);int cxx=floorf(p.x*420),czz=floorf(p.z*420);for(int k=0;k<4;k++){V n2=nrm(add(n,VV((hsh(cxx,k,czz)-.5f)*.05f,0,(hsh(czz,k+9,cxx)-.5f)*.13f)));V rf=mad(rd,n2,-2*dot(rd,n2));if(rf.y<.02f)rf.y=.02f;rf=nrm(rf);float tt=60;int oi,m;V q=mad(p,VV(0,1,0),.004f);tt=trace(q,rf,60,&oi,&m,1);V r1;if(oi>=0)r1=hitcol(q,rf,tt,oi,m,1);else{int b;r1=envp(q,rf,&tt,&b,14.f);}rc=add(rc,mul(r1,.25f));}c=add(c,mul(rc,fr*1.05f));}
 float fg=1-expf(-fmaxf(t-5,0)*.055f);*id=1000+(sn>.5f);return lerp(c,VV(.012f,.019f,.040f),fg);}
static V trc(V ro,V rd,float*dep,int*id){float tm=80;int oi=-1,m=0;float tf=rd.y<-1e-5f?-ro.y/rd.y:1e9;if(tf<tm)tm=tf;tm=trace(ro,rd,tm,&oi,&m,0);float tb=tm;int b=0;V bg=VV(0,0,0);bg=env(ro,rd,&tb,&b);if(b){*dep=tb;*id=2000;return bg;}
 if(oi>=0){*dep=tm;*id=oi*20+m;V c=hitcol(ro,rd,tm,oi,m,0);float fg=1-expf(-fmaxf(tm-6,0)*.04f);return lerp(c,VV(.012f,.019f,.040f),fg);}
 if(tf<80){*dep=tf;return flr(ro,rd,tf,id);}*dep=1e3;*id=3000;return bg;}
/* ---- shots ---- */
static float ez(float t){t=cl(t,0,1);return t*t*t*(t*(t*6-15)+10);}static float eo(float t){t=1-cl(t,0,1);return 1-t*t*t;}
static float cyc(float t,float per){float k=t/per;k-=floorf(k);return .5f-.5f*cosf(k*6.28318f);}
static float ST[]={0,2.1f,4.1f,5.8f,7.5f,9.2f,11.3f,13.3f,17.3f};
static float burstT=-1;static V burstP;static V mouth[4];static int nm;
static Po burp(Bd*B,float k){/*0..1*/float s=B->s;(void)s;Po a=pbase(B),d=pdown(B),pl=ppush(B,0),pb=ppush(B,.95f);for(Po*q=&pl;q;q=q==&pl?&pb:0){float dz=.08f;q->p.z+=dz;for(int i=0;i<2;i++){q->hand[i].z+=dz;q->foot[i].z+=dz;}}
 if(k<.16f)return plerp(a,d,ez(k/.16f));if(k<.28f)return plerp(d,pl,ez((k-.16f)/.12f));if(k<.40f)return plerp(pl,pb,ez((k-.28f)/.12f));if(k<.52f)return plerp(pb,pl,ez((k-.4f)/.12f));if(k<.64f)return plerp(pl,d,ez((k-.52f)/.12f));if(k<.76f)return plerp(d,pjump(B,0),ez((k-.64f)/.12f));float q=(k-.76f)/.24f;return pjump(B,.46f*4*q*(1-q));}
static void addmouth(void){O*o=&ob[no-1];if(nm<4)mouth[nm++]=mad(mad(o->hc,o->hf,.15f),o->hu,-.05f);}
static void setup(float t){no=0;nm=0;T=t;hot=0;bri=1;burstT=-1;for(shot=0;shot<7&&t>=ST[shot+1];shot++);float l=t-ST[shot],D=ST[shot+1]-ST[shot],k=l/D;F=1960;L1=nrm(VV(.55f,.95f,.75f));Lc=mul(VV(1.f,.86f,.70f),1.75f);L2=nrm(VV(-.9f,.45f,-.55f));L2c=mul(VV(.40f,.56f,1.f),1.9f);
 num=0;BZ=-5;BX=0;BY=3.05f;
 if(shot==0){num=2027*eo((l-.05f)/1.15f);cp=VV(.28f-.4f*ez(k),.62f,mx(6.6f,5.3f,eo(k)));ct=VV(0,mx(1.86f,1.93f,k),-1.5f);Lc=mul(Lc,.42f);L1=nrm(VV(.9f,.8f,-.35f));L2c=mul(L2c,1.3f);
  float xs[4]={-1.24f,-.42f,.44f,1.24f};for(int i=0;i<4;i++){Bd*B=&bd[i];Po q=pbase(B);float b=.5f+.5f*sinf(t*5.2f+i*1.7f);q.p.y-=.018f*b;q.p.x=.02f*sinf(t*2.6f+i);q.hd=VV(.12f*sinf(t*2+i*2),.22f,1);
   if(i==1)for(int j=0;j<2;j++){float e=j?1:-1;q.hand[j]=VV(e*.20f*B->s,1.02f*B->s,.02f);q.ep[j]=VV(e,0,-.5f);q.hdir[j]=VV(-e,-.2f,.6f);}
   if(i==2){float w=sinf(t*7);q.hand[1]=VV(.30f,1.5f+.03f*w,.22f);q.hand[0]=VV(.05f,1.42f,.26f);q.hdir[0]=VV(1,0,.2f);q.ep[1]=VV(1,-1,0);}
   if(i==0)for(int j=0;j<2;j++){float e=j?1:-1;q.hand[j].x+=e*.06f;q.hand[j].y+=.03f*sinf(t*9+j*3);}
   if(i==3){for(int j=0;j<2;j++){float a=sinf(t*8+j*3.14f);q.hand[j].z=.18f+.12f*a;q.hand[j].y=1.12f+.1f*a;q.foot[j].y+=fmaxf(0,-a)*.07f;q.kp[j]=VV(0,0,1);}}
   person(i,q,3.1416f+(-.12f*(i-1.5f)),VV(xs[i],0,.15f*(i&1)),0);}tree(VV(-2.75f,0,-3.4f),1.25f);tree(VV(2.85f,0,-3.0f),1.05f);}
 if(shot==1){num=800*k;BX=.35f;BZ=-6.2f;BY=3.35f;cp=VV(mx(-1.35f,-.55f,ez(k)),mx(.72f,.95f,k),mx(4.6f,4.25f,k));ct=VV(mx(.10f,.05f,k),1.02f,-.4f);L1=nrm(VV(-.5f,.9f,.75f));L2=nrm(VV(.9f,.5f,-.5f));
  V ps[4]={{-.42f,0,1.25f},{.38f,0,.25f},{-.75f,0,-1.05f},{.62f,0,-1.9f}};for(int i=0;i<4;i++){float c=cyc(l+.06f*i+.12f,.62f);c=powf(c,.85f);person(i,psquat(&bd[i],c),-.28f+.06f*i,ps[i],0);addmouth();}tree(VV(-2.7f,0,-3.6f),1.2f);tree(VV(2.6f,0,-3.2f),1.1f);}
 if(shot==2){num=800+400*k;BX=2.15f;BZ=-8.8f;BY=4.0f;cp=VV(mx(-1.25f,-.75f,ez(k)),mx(.24f,.34f,k),mx(2.35f,2.2f,k));ct=VV(.02f,.50f,-.35f);F=1720;L1=nrm(VV(-.75f,.9f,.45f));L2=nrm(VV(.9f,.4f,-.6f));
  person(1,ppush(&bd[1],cyc(l+.1f,.56f)),-.42f,VV(-.10f,0,.55f),0);addmouth();person(2,ppush(&bd[2],cyc(l+.38f,.56f)),-.42f,VV(.95f,0,-.75f),0);addmouth();tree(VV(-1.35f,0,-3.8f),1.1f);tree(VV(3.1f,0,-4.6f),1.35f);}
 if(shot==3){num=1200+400*k;BX=-.1f;BZ=-7.4f;BY=3.45f;cp=VV(mx(.5f,-.35f,ez(k)),mx(.95f,.85f,k),mx(4.8f,4.4f,k));ct=VV(0,.82f,0);L1=nrm(VV(.4f,1.f,.65f));L2=nrm(VV(-.5f,.5f,-.9f));float c=cyc(l+.18f,.85f);c=ss(.06f,.94f,c);float dd=.735f,th=.55f;V dr=VV(cosf(th),0,-sinf(th));float yA=atan2f(dr.x,dr.z);
  person(0,psit(&bd[0],c),yA,mul(dr,-dd),c>.8f);addmouth();person(3,psit(&bd[3],c),yA+3.14159f,mul(dr,dd-.03f),c>.8f);addmouth();tree(VV(-2.5f,0,-3.4f),1.2f);tree(VV(2.4f,0,-3.4f),1.1f);}
 if(shot==4){num=1600+227*k;BX=-3.7f;BZ=-6.6f;BY=4.0f;cp=VV(mx(2.5f,2.05f,ez(k)),mx(1.05f,.82f,k),mx(3.1f,3.3f,k));ct=VV(.10f,.72f,.05f);F=1800;L1=nrm(VV(.6f,.95f,.7f));L2=nrm(VV(-.8f,.45f,-.6f));
  float q=l/.85f+.02f;q-=floorf(q);float lg,bk,ar;if(q<.42f){lg=ez(q/.24f);bk=ez((q-.12f)/.2f);ar=ez((q-.24f)/.16f);}else{ar=1-ez((q-.44f)/.16f);bk=1-ez((q-.52f)/.2f);lg=1-ez((q-.6f)/.38f);}
  float yaw=1.12f;V at=VV(-.42f,0,-.12f);Po p=prow(&bd[2],lg,bk,ar);V hl=W(mad(p.hand[0],VV(-.15f,-.25f,1),.045f),cosf(yaw),sinf(yaw),at),hr=W(mad(p.hand[1],VV(.15f,-.25f,1),.045f),cosf(yaw),sinf(yaw),at);person(2,p,yaw,at,0);addmouth();rower(at,yaw,hl,hr,p.p.z,-l*13);tree(VV(-4.3f,0,-2.6f),1.15f);tree(VV(-.55f,0,-5.4f),.95f);}
 if(shot==5){float u=l<1.0f?l/1.0f*.76f*1.0f:.76f+.24f*(l-1.0f)/1.1f*.62f;/*slow-mo jump*/ if(l<1.0f)u=ez(0)*0+l*.76f;BX=.35f;BZ=-6.f;BY=3.2f;num=1827+200*ss(0,1.28f,l);if(l>1.3f)num=2027;hot=ss(1.28f,1.42f,l);bri=1+.9f*expf(-powf((l-1.36f)/.12f,2));
  cp=VV(mx(-.75f,.28f,ez(k)),mx(.42f,.30f,k),mx(3.9f,3.95f,k));ct=VV(0,mx(1.0f,1.52f,ez(l/1.25f)),-.3f);F=1700;L1=nrm(VV(-.5f,.9f,.8f));
  int id[3]={3,0,1};V ps[3]={{0,0,.35f},{-1.15f,0,-1.3f},{1.12f,0,-1.45f}};for(int i=0;i<3;i++){float uu=cl(u-(i?.025f*i:0),0,.999f);person(id[i],burp(&bd[id[i]],uu),-.12f+.12f*i,ps[i],uu>.8f);addmouth();}burstT=l-1.0f;burstP=VV(0,0,.35f);tree(VV(-2.7f,0,-3.4f),1.2f);tree(VV(2.7f,0,-3.2f),1.1f);}
 if(shot==6){num=2027;hot=1;bri=1.05f+.1f*sinf(l*9);cp=VV(mx(-.45f,.35f,ez(k)),mx(.85f,1.05f,k),mx(5.5f,6.3f,eo(k)));ct=VV(0,mx(1.50f,1.72f,k),-.5f);L1=nrm(VV(-.4f,.8f,.95f));
  float xs[4]={-1.06f,-.37f,.38f,1.06f};int id[4]={0,1,2,3};for(int i=0;i<4;i++){Po q=pcheer(&bd[id[i]],t+i*.37f,1);person(id[i],q,.30f*(1.5f-i)*-.6f,VV(xs[i],0,(i==0||i==3)?.25f:-.05f),1);addmouth();}tree(VV(-2.75f,0,-3.4f),1.25f);tree(VV(2.85f,0,-3.0f),1.05f);}
 if(shot==7){num=227;hot=0;bri=.95f;cp=VV(mx(-.45f,-.2f,k),mx(.95f,1.02f,k),mx(5.9f,5.5f,k));ct=VV(-.02f,mx(2.0f,2.02f,k),-1);L1=nrm(VV(.6f,.9f,.6f));float c=powf(cyc(l+.1f,1.05f),.9f);person(1,psquat(&bd[1],c),.42f,VV(.52f,0,1.0f),0);addmouth();tree(VV(-2.75f,0,-3.4f),1.25f);tree(VV(2.85f,0,-3.0f),1.05f);}
 cp.x+=.012f*sinf(t*2.3f);cp.y+=.008f*sinf(t*3.1f+1);
 if(shot>=1&&shot<=5)ct.y-=.30f;if(shot==6)ct.y-=cov?-.36f:.36f;
 cz=nrm(sub(ct,cp));cx=nrm(cross(cz,VV(0,1,0)));cyy=cross(cx,cz);}
static float*hdr,*dpt;static int*idb;static int WW,HH;static float S;
static V ray(float x,float y){return nrm(add(add(mul(cx,(x-WW*.5f)/(F*S)),mul(cyy,(HH*.5f-y)/(F*S))),cz));}
static int proj(V p,float*x,float*y,float*z){V d=sub(p,cp);*z=dot(d,cz);if(*z<.15f)return 0;*x=WW*.5f+dot(d,cx)/ *z*F*S;*y=HH*.5f-dot(d,cyy)/ *z*F*S;return 1;}
static void sprite(V p,float rad,float blur,V col,float al,int additive){float x,y,z;if(!proj(p,&x,&y,&z))return;float r=rad/z*F*S+blur*S;float rr=r+1;int x0=x-rr,x1=x+rr+1,y0=y-rr,y1=y+rr+1;if(x1<0||y1<0||x0>=WW||y0>=HH)return;if(x0<0)x0=0;if(y0<0)y0=0;if(x1>=WW)x1=WW-1;if(y1>=HH)y1=HH-1;float dist=len(sub(p,cp));
 for(int j=y0;j<=y1;j++)for(int i=x0;i<=x1;i++){int q=j*WW+i;if(dpt[q]<dist)continue;float d=hypotf(i+.5f-x,j+.5f-y);float a;if(additive==3){float an=atan2f(i+.5f-x,-(j+.5f-y));float w=6.28318f/5;an=fabsf(an-w*floorf(an/w+.5f));float rr2=r*.42f/(cosf(an)*.42f+sinf(an)*(1-.42f*cosf(w*.5f))/sinf(w*.5f));a=1-ss(rr2-1.f,rr2+.6f,d);}else if(additive==2){a=d/r;a=a<1?(1-a)*(1-a):0;}else a=1-ss(r-1.2f-blur*.25f*S,r+.6f,d);a*=al;if(a<=0)continue;for(int c=0;c<3;c++){float v=(&col.x)[c];float*h=&hdr[q*3+c];*h=additive==2||additive==1?*h+v*a:mx(*h,v,a);}}}
static void lightstr(V a,V b,float sag,int n,int seed){V pr=a;for(int i=1;i<=60;i++){float u=i/60.f;V p=lerp(a,b,u);p.y-=sag*4*u*(1-u);/*wire*/float x0,y0,z0,x1,y1,z1;if(proj(pr,&x0,&y0,&z0)&&proj(p,&x1,&y1,&z1)){int m=fmaxf(fabsf(x1-x0),fabsf(y1-y0))+1;if(m<3000)for(int k=0;k<m;k++){float q=(float)k/m;int X=mx(x0,x1,q),Y=mx(y0,y1,q);if(X>=0&&Y>=0&&X<WW&&Y<HH-1&&dpt[Y*WW+X]>z0)for(int c=0;c<3;c++){hdr[(Y*WW+X)*3+c]=hdr[(Y*WW+X)*3+c]*.4f+.004f;}}}pr=p;}
 for(int i=0;i<n;i++){float u=(i+.5f)/n;V p=lerp(a,b,u);p.y-=sag*4*u*(1-u)+.07f;float tw=.72f+.28f*sinf(T*3.2f+hsh(i,seed,3)*40);V c=lerp(VV(1.f,.86f,.62f),VV(1.f,.36f,.12f),hot*(.35f+.65f*(i&1)));sprite(p,.036f,.6f,mul(c,3.4f*tw),1,0);sprite(p,.30f,0,mul(c,.34f*tw),1,2);}}
void render(float t,int w,int h,unsigned char*out){WW=w;HH=h;S=h/1920.f;setup(t);int N=w*h;hdr=malloc(N*12);dpt=malloc(N*4);idb=malloc(N*4);
#pragma omp parallel for schedule(dynamic,4)
 for(int y=0;y<h;y++)for(int x=0;x<w;x++){int q=y*w+x;V c=trc(cp,ray(x+.5f,y+.5f),&dpt[q],&idb[q]);hdr[q*3]=c.x;hdr[q*3+1]=c.y;hdr[q*3+2]=c.z;}
 float*h2=malloc(N*12);memcpy(h2,hdr,N*12);
#pragma omp parallel for schedule(dynamic,4)
 for(int y=1;y<h-1;y++)for(int x=1;x<w-1;x++){int q=y*w+x;int e=0;int nb[4]={q-1,q+1,q-w,q+w};float l0=hdr[q*3+1];for(int k=0;k<4;k++){if(idb[nb[k]]!=idb[q]||fabsf(dpt[nb[k]]-dpt[q])>.03f*dpt[q]+.01f&&idb[q]<1000)e=1;float l1=hdr[nb[k]*3+1];if(idb[q]<1000&&fabsf(l1-l0)>.10f*(l1+l0)+.03f)e=1;}if(!e)continue;static const float o[4][2]={{.125f,.625f},{.375f,.125f},{.625f,.875f},{.875f,.375f}};V s=VV(0,0,0);for(int k=0;k<4;k++){float d;int i;V c=trc(cp,ray(x+o[k][0],y+o[k][1]),&d,&i);/*tone-weighted*/float lw=1/(1+fmaxf(c.x,fmaxf(c.y,c.z)));s=add(s,mul(c,lw));}s=mul(s,.25f);float lw=1/fmaxf(1-fmaxf(s.x,fmaxf(s.y,s.z)),.02f);h2[q*3]=s.x*lw;h2[q*3+1]=s.y*lw;h2[q*3+2]=s.z*lw;}
 free(hdr);hdr=h2;
 /* tree lights */
 for(int i=0;i<no;i++)if(ob[i].g[1].n&&ob[i].g[1].m[0]==TREE){O*o=&ob[i];float H=o->g[1].ay[36]+.45f;V b=VV(o->g[0].ax[0],0,o->g[0].az[0]);for(int k=0;k<64;k++){float u=(k+.5f)/64;float y=mx(.45f,H,u),a=k*2.4f;float r=mx(.86f,.06f,u)*H*.36f*(.93f+.1f*hsh(k,2,1));V p=add(b,VV(cosf(a)*r,y,sinf(a)*r));float tw=.55f+.45f*sinf(T*3+k*2.1f);V c=lerp(VV(1.f,.85f,.6f),VV(1.f,.4f,.15f),hot*.6f);sprite(p,.017f,.4f,mul(c,3*tw),1,0);sprite(p,.12f,0,mul(c,.22f*tw),1,2);}V tp=add(b,VV(0,H+.40f,0));tp=mad(tp,nrm(sub(cp,tp)),.15f);sprite(tp,.5f,0,VV(.40f,.10f,.03f),1,2);sprite(tp,.135f,0,VV(2.6f,.62f,.16f),1,3);}
 lightstr(VV(-3.6f,4.5f,-4.2f),VV(3.4f,4.9f,-4.4f),.55f,17,1);lightstr(VV(-4.2f,3.2f,2.f),VV(2.6f,4.9f,-4.0f),.6f,19,2);lightstr(VV(4.2f,3.3f,1.6f),VV(-2.6f,4.8f,-4.0f),.6f,19,3);
 /* breath */
 for(int i=0;i<nm;i++)for(int k=0;k<7;k++){float ph=T*1.6f+i*.4f+k*.05f;float a=ph-floorf(ph);V f=ob[i].hf;V p=add(mad(mouth[i],f,a*.32f),VV(.02f*sinf(k*3.f),a*.10f+.012f*(k%3),0));sprite(p,.03f+.12f*a,0,VV(.5f,.6f,.8f),.10f*(1-a)*ss(0,.15f,a),2);}
 /* snow */
 for(int i=0;i<1500;i++){float a=hsh(i,1,5),b=hsh(i,2,5),c=hsh(i,3,5),d=hsh(i,4,5);float sp=.55f+.5f*d;V p=VV((a-.5f)*11,0,mx(5.8f,-7.f,b));float y=c*7-T*sp;y-=floorf(y/7)*7;p.y=y;p.x+=.22f*sinf(T*.9f+i)+.1f*T;float dz=len(sub(p,cp));if(dz<.5f)continue;float fo=6;float bl=fabsf(1/dz-1/fo)*7.5f;float r=.007f+.007f*hsh(i,9,5);float al=.85f/(1+bl*bl*.045f);if(dz<1.3f)al*=.5f;V col=lerp(VV(.55f,.62f,.78f),VV(1.1f,.62f,.42f),hot*.7f);sprite(p,r,bl,col,al,0);}
 if(burstT>=0)for(int i=0;i<260;i++){float a=hsh(i,1,8)*6.283f,v=.6f+2.0f*hsh(i,2,8),u=1.2f+2.6f*hsh(i,3,8);float b=burstT*.62f;V p=VV(burstP.x+cosf(a)*(.1f+v*b),.02f+u*b-4.9f*b*b,burstP.z+sinf(a)*(.1f+v*b));if(p.y<0)continue;sprite(p,.006f+.012f*hsh(i,4,8),.7f,lerp(VV(.8f,.88f,1.f),VV(1.3f,.75f,.5f),hot*.6f),.85f*(1-ss(.5f,1.1f,burstT)),0);}
 if(shot==6||(shot==5&&hot>0)){float ft=T-(ST[5]+1.3f);for(int i=0;i<340;i++){float s1=hsh(i,1,9),s2=hsh(i,2,9),s3=hsh(i,3,9);float side=i&1?1:-1;float u=3.2f+2.5f*s1;float b=ft;float dr=1-expf(-b*1.6f);V p=VV(side*(2.3f-2.9f*s2*dr)+.1f*sinf(b*4+i),.4f+u*dr*1.1f-.42f*b*b*(.5f+s3*.5f),-1.6f+2.8f*s3);if(p.y<.02f)continue;float fl=.35f+.65f*fabsf(sinf(b*7+i*1.3f));V c=i%3==0?VV(1.6f,.42f,.12f):VV(1.05f,.96f,.82f);sprite(p,.021f*fl+.006f,.4f,mul(c,fl),.95f,0);}}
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
