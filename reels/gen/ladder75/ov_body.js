const c=document.getElementById('c').getContext('2d'),IV='#F1EDE4',SB='#D3D0DA',PT='#FF5B2E',K="'Noto Sans CJK KR'";
const ST=[0,1.8,4.3,6.8,9.2,11.6,14.0,15.6,17.4],PER=[0,.48,.52,.50,.48,.48],cl=(v,a,b)=>Math.max(a,Math.min(b,v)),eo=t=>1-Math.pow(1-cl(t,0,1),3),back=t=>{t=cl(t,0,1);return 1+2.2*Math.pow(t-1,3)+1.2*Math.pow(t-1,2)};
function T(t,x,y,f,col,al,ls){c.font=f;c.fillStyle=col;c.textAlign=al||'left';c.letterSpacing=(ls||0)+'px';c.fillText(t,x,y);c.letterSpacing='0px'}
function W(t,f,ls){c.font=f;c.letterSpacing=(ls||0)+'px';const w=c.measureText(t).width;c.letterSpacing='0px';return w}
function scr(y0,y1,a){const g=c.createLinearGradient(0,y0,0,y1);for(let i=0;i<=8;i++){const u=i/8;g.addColorStop(u,'rgba(8,11,20,'+a*u*u*(3-2*u)+')')}c.fillStyle=g;c.fillRect(0,Math.min(y0,y1),1080,Math.abs(y1-y0))}
function low(y,a){scr(y,1500,a);const g=c.createLinearGradient(0,1500,0,1760);g.addColorStop(0,'rgba(8,11,20,'+a+')');g.addColorStop(1,'rgba(8,11,20,'+a*.5+')');c.fillStyle=g;c.fillRect(0,1500,1080,420)}
const EX=[['스쿼트','둘이 박자 맞추기'],['런지','한 발씩 번갈아'],['푸시업','힘들면 무릎 대고'],['점핑잭','가볍게, 크게'],['점프','착지는 사뿐히']];
function sh(b){c.shadowColor='rgba(8,11,20,.75)';c.shadowBlur=b}
function head(){c.save();sh(16);T('GYM BASECAMP',60,196,'24px GM',IV,'left',5);T('CHALLENGE — 75',960,196,'24px GM',IV,'right',3);c.restore()}
/* 진행 막대: 3세트 x 5동작 */
function bar(done,cur){for(let i=0;i<15;i++){const x=60+i*64+Math.floor(i/5)*12;c.fillStyle='rgba(241,237,228,.28)';c.fillRect(x,1446,56,10);if(i<done){c.fillStyle=IV;c.fillRect(x,1446,56,10)}else if(i===done&&cur>0){c.fillStyle=PT;c.fillRect(x,1446,56*cur,10)}}}
function num(n,x,y,sz,al){c.save();sh(24);T(String(n),x,y,sz+'px BS',IV,al||'right',0);c.restore()}
window.F=t=>{c.clearRect(0,0,1080,1920);let s=0;while(s<8&&t>=ST[s+1])s++;const l=t-ST[s];
 if(s===0){scr(800,0,.55);head();c.save();sh(36);const z=1+.05*(1-eo(l/.25));c.translate(60,560);c.scale(z,z);c.translate(-60,-560);
  T('새해 첫 주,',60,360,'900 104px '+K,IV,'left',-4);const f='900 150px '+K;T('딱',60,536,f,IV,'left',-6);const x=60+W('딱',f,-6)+30;T('75',x,540,'230px BS',IV,'left',2);T('번',x+W('75','230px BS',2)+12,536,f,IV,'left',-6);c.restore();
  low(1180,.72);c.save();c.fillStyle='rgba(8,11,20,.86)';c.fillRect(60,1400,790,84);c.fillStyle=PT;c.fillRect(60,1400,10,84);T('5동작 × 5번 × 3세트, 친구랑 같이',100,1458,'700 43px '+K,IV,'left',-1);c.restore();return}
 if(s<=5){scr(250,0,.4);low(1080,.86);const e=EX[s-1],D=ST[s+1]-ST[s],a=eo(l/.22),n=Math.min(5,Math.floor(l/PER[s]));
  c.save();sh(24);c.globalAlpha=.25+.75*a;c.translate(-40*(1-a),0);T(e[1],60,1252,'700 42px '+K,SB,'left',-1);T(e[0],56,1370,'900 '+(e[0].length>3?112:128)+'px '+K,IV,'left',-5);c.restore();
  c.save();sh(24);T('/5',960,1368,'700 64px BS',SB,'right');const w5=W('/5','700 64px BS');const z=n>0?1+.18*Math.max(0,1-((l%PER[s])/.14)):1;c.translate(960-w5-10,1370);c.scale(z,z);T(String(n),0,0,'210px BS',IV,'right');c.restore();
  T('SET 1 / 3',60,1518,'24px GM',SB,'left',4);bar(s-1,Math.min(1,l/D));return}
 if(s===6){low(1040,.88);head();const id=Math.min(2,Math.floor(l/.53)),ll=l-id*.53;const tot=[50,75,75][id];const b=back(ll/.22);
  c.save();sh(30);c.globalAlpha=eo(ll/.08);c.translate(540,1345);c.scale(.8+.2*b,.8+.2*b);
  if(id<2){T('SET '+(id+2)+' / 3',0,-150,'32px GM',SB,'center',6);T(String(tot),0,0,'300px BS',IV,'center',0)}else{T('75',0,0,'330px BS',PT,'center',0);T('완료!',0,100,'900 72px '+K,IV,'center',-3)}c.restore();
  bar(id===0?10:15,0);return}
 scr(1000,0,.92);head();c.save();sh(26);const L=[['5동작 × 5번 × 3세트','900 88px '+K,350,IV,-4],['= 75번','900 120px '+K,486,IV,-5]];L.forEach((r,i)=>{const b=eo((l-i*.13)/.25);c.globalAlpha=b;T(r[0],60-30*(1-b),r[2],r[1],r[3],'left',r[4])});
 const b1=eo((l-.36)/.25);c.globalAlpha=b1;T('스쿼트 · 런지 · 푸시업 · 점핑잭 · 점프',60-30*(1-b1),590,'700 44px '+K,SB,'left',-1);
 const b2=eo((l-.56)/.25);c.globalAlpha=b2;T('처음이면 3번씩 2세트 = 30번',60,712,'700 44px '+K,IV,'left',-1);T('아프면 바로 멈추기',60,772,'700 40px '+K,SB,'left',-1);c.restore();
 low(1330,.8);if(l>.85){const b=back((l-.85)/.32);c.save();c.translate(370,1452);c.scale(.8+.2*b,.8+.2*b);c.globalAlpha=eo((l-.85)/.15);c.fillStyle=PT;c.beginPath();c.roundRect(-310,-50,620,100,8);c.fill();T('같이 할 1명 태그하기',0,17,'900 50px '+K,'#080B14','center',-2);c.restore()}};
window.C=()=>{F(1.0)};
