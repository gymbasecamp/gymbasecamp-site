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
