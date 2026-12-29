static V shade(V p,V n,V v,V alb,float ro,float f0,float sh,float a,float sss){V c=VV(0,0,0);float nv=fmaxf(dot(n,v),.02f);
 V Ls[2]={L1,L2};V Cs[2]={mul(Lc,sh),mul(L2c,.35f+.65f*a)};
 for(int i=0;i<2;i++){float nl=dot(n,Ls[i]);V w=VV(cl((nl+sss)/(1+sss),0,1),cl((nl+sss*.35f)/(1+sss*.35f),0,1),cl((nl+sss*.2f)/(1+sss*.2f),0,1));c=add(c,had(had(alb,w),Cs[i]));if(nl>0){V h=nrm(add(Ls[i],v));float nh=fmaxf(dot(n,h),0),al=ro*ro,q=nh*nh*(al*al-1)+1,Dg=al*al/(3.1416f*q*q),k=(ro+1)*(ro+1)/8,Gg=1/((nl*(1-k)+k)*(nv*(1-k)+k)*4);float fr=f0+(1-f0)*powf(1-fmaxf(dot(h,v),0),5);c=add(c,mul(Cs[i],fminf(Dg*Gg*fr,6)*nl));}}
 V up=lerp(VV(.08f,.105f,.21f),VV(.21f,.19f,.27f),dw),dn=lerp(VV(.032f,.034f,.05f),VV(.12f,.08f,.065f),dw);V am=lerp(dn,up,n.y*.5f+.5f);c=add(c,mul(had(alb,am),a*1.5f));
 float bk=cl(dot(n,VV(SD.x,0,SD.z))*.5f+.5f,0,1);float fr=powf(1-nv,3.5f)*a;c=add(c,mul(lerp(VV(.15f,.17f,.32f),VV(1.5f,.62f,.25f),dw*bk),fr*(.25f+.75f*bk)*.75f));return c;}
