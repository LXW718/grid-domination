// Node.js >=18. Run next to cases.json. No packages required.
import {readFileSync} from 'node:fs';
import {strict as assert} from 'node:assert';
const data=JSON.parse(readFileSync(new URL('cases.json',import.meta.url),'utf8'));
function on([x,y],[u,v],[a,b]){return (x-a)*(v-b)===(y-b)*(u-a)}
for(let n=13;n<=40;n++){
 const P=data[n], m=P.length, used=new Set(P.map(String)), pairs=[];
 assert.equal(used.size,m);
 assert(P.every(p=>p.length===2 && p.every(t=>Number.isInteger(t)&&t>=1&&t<=n)));
 let triples=0;
 for(let i=0;i<m;i++)for(let j=0;j<i;j++){
   pairs.push([P[i],P[j]]);
   for(let k=0;k<j;k++){triples++;assert(!on(P[i],P[j],P[k]),'collinear triple on board '+n);}
 }
 let H={},empty=0;
 for(let x=1;x<=n;x++)for(let y=1;y<=n;y++){
   if(used.has(String([x,y])))continue;
   let count=0;
   for(const [a,b] of pairs) if(on(a,b,[x,y])) count++;
   assert(count>0,'uncovered '+[n,x,y]);
   empty++; H[count]=(H[count]||0)+1;
 }
 assert.equal(empty,n*n-m);
 if(n===26){
   assert.equal(m,22);
   assert(P.every(([x,y])=>used.has(String([27-x,27-y]))));
   assert.deepEqual(H,{1:184,2:224,3:134,4:68,5:28,6:14,7:2});
 }
 console.log('n='+n,'points='+m,'triples='+triples,'covered='+empty,'multiplicity='+JSON.stringify(H));
}
console.log('PASS: 28 boards');

// Check the global lower bound separately from the 28 upper bounds.
await import('./lower26.mjs');

// The existing workflow invokes this entry point on GitHub-hosted Ubuntu.
if(process.env.GITHUB_ACTIONS==='true' || process.argv.includes('--audits')){
  await import('./audits.mjs');
}
