static V sky(V d){float e=d.y,ep=fmaxf(e,0);float az=atan2f(d.x,-d.z);
 V c=lerp(VV(2.0f,1.92f,1.78f),VV(1.05f,1.45f,2.1f),ss(0,.55f,ep));
 float cf=fbm(VV(az*2.2f+4.7f,e*9.f,3));c=lerp(c,VV(1.9f,1.95f,2.0f),ss(.5f,.8f,cf)*ss(.05f,.4f,e)*.5f);
 float w;float a=bld(az,e,24,31,.030f,.150f,&w);c=lerp(c,VV(.60f,.66f,.78f),a);
 a=bld(az+.013f,e,11.5f,57,-.02f,.120f,&w);c=lerp(c,VV(.34f,.38f,.48f),a);
 return c;}
static float BXW=-5.2f;
static V wallc(float u,float y,float side){float st=fbm(VV(u*2.3f,y*1.2f,side)),dr=fbm(VV(u*11,y*.9f,side+4));
 V c=mul(VV(.40f,.385f,.37f),.75f+.45f*st+.18f*dr);
 if(y<.22f)c=mul(VV(.07f,.07f,.08f),.8f+.4f*dr);
 else if(y<1.05f){float pn=u/.30f;pn=fabsf(pn-floorf(pn+.5f))*.30f;c=mul(VV(.14f,.10f,.075f),(.75f+.5f*dr)*(1-.5f*(1-ss(.004f,.010f,pn))));}
 if(y>3.55f){float rb=u/1.2f;rb=fabsf(rb-floorf(rb+.5f));c=mul(VV(.030f,.034f,.050f),.8f+.5f*ss(.40f,.5f,rb));}
 if(y>3.15f&&y<3.2f)c=VV(.07f,.07f,.08f);
 return c;}
static int fence(float u,float y,float side,V*o){
 if(side==0&&u>-2.75f&&u<2.75f&&y>.92f&&y<3.2f){float m=u/1.10f;m=fabsf(m-floorf(m+.5f))*1.10f;if(m<.028f||fabsf(y-2.02f)<.03f||y<.97f||y>3.15f||fabsf(u)>2.70f){*o=VV(.035f,.038f,.045f);return 1;}return 0;}
 *o=wallc(u,y,side);return 1;}
