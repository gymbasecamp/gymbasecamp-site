const {chromium}=require('/opt/node22/lib/node_modules/playwright');
(async()=>{const b=await chromium.launch(),p=await b.newPage({viewport:{width:1080,height:1350}});
for(let i=1;i<=6;i++){await p.goto('file:///home/claude/lad/card/c.html#'+i);await p.reload();await p.evaluate(()=>document.fonts.ready);await p.waitForTimeout(400);await p.screenshot({path:`s${i}.jpg`,type:'jpeg',quality:93})}await b.close()})();
