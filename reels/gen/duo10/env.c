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
