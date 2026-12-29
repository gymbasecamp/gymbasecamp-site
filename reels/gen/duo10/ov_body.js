const c=document.getElementById('c').getContext('2d'),IV='#F1EDE4',SB='#D3D0DA',PT='#FF5B2E',K="'Noto Sans CJK KR'";
const ST=[0,2.2,4.3,6.4,8.2,10.1,12.0,13.5,16.6],cl=(v,a,b)=>Math.max(a,Math.min(b,v)),eo=t=>1-Math.pow(1-cl(t,0,1),3),back=t=>{t=cl(t,0,1);return 1+2.2*Math.pow(t-1,3)+1.2*Math.pow(t-1,2)};
function T(t,x,y,f,col,al,ls){c.font=f;c.fillStyle=col;c.textAlign=al||'left';c.letterSpacing=(ls||0)+'px';c.fillText(t,x,y);c.letterSpacing='0px'}
function W(t,f,ls){c.font=f;c.letterSpacing=(ls||0)+'px';const w=c.measureText(t).width;c.letterSpacing='0px';return w}
function scr(y0,y1,a){const g=c.createLinearGradient(0,y0,0,y1);for(let i=0;i<=8;i++){const u=i/8;g.addColorStop(u,'rgba(8,11,20,'+a*u*u*(3-2*u)+')')}c.fillStyle=g;c.fillRect(0,Math.min(y0,y1),1080,Math.abs(y1-y0))}
function low(y,a){scr(y,1500,a);c.fillStyle='rgba(8,11,20,'+a+')';const g=c.createLinearGradient(0,1500,0,1760);g.addColorStop(0,'rgba(8,11,20,'+a+')');g.addColorStop(1,'rgba(8,11,20,'+a*.45+')');c.fillStyle=g;c.fillRect(0,1500,1080,420)}
const EX=[['스쿼트','일어날 때 하이파이브'],['푸시업','올라올 때 손바닥 터치'],['런지','둘이 박자 맞추기'],['점핑잭','크게, 가볍게'],['등 대고 버티기','먼저 일어나면 지는 거']];
function sh(b){c.shadowColor='rgba(8,11,20,.75)';c.shadowBlur=b}
function head(){c.save();sh(16);T('GYM BASECAMP',60,196,'24px GM',IV,'left',5);T('FIRST WORKOUT — 2027',960,196,'24px GM',IV,'right',3);c.restore()}
function title(l){c.save();sh(36);const s=1+.05*(1-eo(l/.25));c.translate(60,560);c.scale(s,s);c.translate(-60,-560);T('새해 첫 운동,',60,360,'900 104px '+K,IV,'left',-4);const f='900 150px '+K;T('둘이서',60,536,f,IV,'left',-6);const x=60+W('둘이서',f,-6)+34;T('10',x,538,'182px BS',IV,'left',2);T('분',x+W('10','182px BS',2)+12,536,f,IV);c.restore()}
window.F=t=>{c.clearRect(0,0,1080,1920);let s=0;while(s<7&&t>=ST[s+1])s++;const l=t-ST[s];
 if(s===0){scr(760,0,.62);head();title(l);low(1180,.72);const a=l<.0?1:1;c.save();c.globalAlpha=a;c.fillStyle='rgba(8,11,20,.86)';c.fillRect(60,1400,770,84);c.fillStyle=PT;c.fillRect(60,1400,10,84);T('준비물은 친구 한 명, 맨몸이면 돼요',100,1458,'700 43px '+K,IV,'left',-1);c.restore();return}
 if(s<=5){scr(250,0,.4);low(1080,.86);const e=EX[s-1],D=ST[s+1]-ST[s],a=eo(l/.22);c.save();sh(24);c.globalAlpha=.25+.75*a;c.translate(-40*(1-a),0);T(e[1],60,1252,'700 42px '+K,SB,'left',-1);T(e[0],56,1370,'900 '+(e[0].length>5?88:108)+'px '+K,IV,'left',-5);c.restore();
  c.save();sh(24);T('초',960,1368,'900 60px '+K,IV,'right');const z=.6+.4*back(l/.3);c.translate(960-W('초','900 60px '+K)-12,1370);c.scale(z,z);T('45',0,0,'180px BS',IV,'right');c.restore();
  for(let i=0;i<5;i++){const x=60+i*182,p=i<s-1?1:i===s-1?l/D:0;c.fillStyle='rgba(241,237,228,.28)';c.fillRect(x,1424,172,10);c.fillStyle=i===s-1?PT:IV;c.fillRect(x,1424,172*p,10)}return}
 if(s===6){low(1120,.8);const z=.7+.3*back((l-.38)/.3);if(l>.38){c.save();sh(30);c.translate(510,1390);c.scale(z,z);c.globalAlpha=eo((l-.38)/.12);T('10분 끝!',0,0,'900 150px '+K,IV,'center',-7);c.restore()}return}
 scr(860,0,.78);head();c.save();sh(26);const L=[['45초 하고 15초 쉬고','900 92px '+K,350,IV,-4],['5동작 × 2바퀴 = 10분','900 80px '+K,462,IV,-4]];L.forEach((r,i)=>{const b=eo((l-i*.13)/.25);c.globalAlpha=b;T(r[0],60-30*(1-b),r[2],r[1],r[3],'left',r[4])});
 ['스쿼트 · 푸시업 · 런지','점핑잭 · 등 대고 버티기'].forEach((r,i)=>{const b=eo((l-.36-i*.12)/.25);c.globalAlpha=b;T(r,60-30*(1-b),562+i*62,'700 46px '+K,SB,'left',-1)});const b0=eo((l-.62)/.25);c.globalAlpha=b0;T('처음이면 1바퀴만, 아프면 바로 멈추기',60,712,'700 40px '+K,IV,'left',-1);c.restore();
 low(1330,.8);if(l>.95){const b=back((l-.95)/.32);c.save();c.translate(370,1452);c.scale(.8+.2*b,.8+.2*b);c.globalAlpha=eo((l-.95)/.15);c.fillStyle=PT;c.beginPath();c.roundRect(-310,-50,620,100,8);c.fill();T('같이 할 1명 태그하기',0,17,'900 50px '+K,'#080B14','center',-2);c.restore()}};
window.C=()=>{F(1.1)};
