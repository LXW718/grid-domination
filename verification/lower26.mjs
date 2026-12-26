// Exact certificate for I_26 >= 12. Run with Node.js 18 or later.
// Independent of the construction in cases.json. See Sections 4.1 and 4.2 of the paper.
import assert from 'node:assert/strict';
import {readFileSync} from 'node:fs';
const n=26, N=n*n;
const range=k=>Array.from({length:k},(_,i)=>i);
const V=range(N), x=V.map(p=>Math.floor(p/n)), y=V.map(p=>p%n);
const dist=t=>Math.min(t,n-1-t);
const add=(a,b)=>a+b;
const [[A],...rows]=readFileSync(new URL('weights26.txt',import.meta.url),'utf8')
  .trim().split(/\r?\n/).map(s=>s.trim().split(/\s+/).map(Number));
assert.equal(A,11763);
assert.equal(rows.length,13);
rows.forEach((row,i)=>{
  assert.equal(row.length,13-i);
  assert(row.every(t=>Number.isInteger(t)&&0<=t&&t<3000));
});
const w=V.map(p=>{
  const u=dist(x[p]),v=dist(y[p]);
  return rows[Math.min(u,v)][Math.abs(u-v)];
});
const W=w.reduce(add);
function gcd(a,b){while(b) [a,b]=[b,a%b]; return a;}
function direction(p,q){
  let u=x[q]-x[p],v=y[q]-y[p];
  const g=gcd(Math.abs(u),Math.abs(v));
  u/=g; v/=g;
  if(u<0 || (u===0 && v<0)){u=-u;v=-v;}
  return 51*u+v;
}
const table=()=>V.map(()=>new Int32Array(N));
const dir=table(),charge=table(),cost=table();
const score=[],cut=[];
for(const p of V){
  const masses=new Map();
  for(const q of V) if(q!==p){
    const t=dir[p][q]=direction(p,q);
    const initial=w[p]-((x[p]===x[q] || y[p]===y[q])?A:0);
    masses.set(t,(masses.get(t)??initial)+w[q]);
  }
  for(const q of V) if(p!==q) charge[p][q]=masses.get(dir[p][q]);
  const top=[...masses.values()].sort((a,b)=>b-a).slice(0,10);
  cut[p]=top[9];
  assert(cut[p]>=2*w[p]);
  score[p]=top.reduce(add)-18*w[p];
}
const M=Math.max(...score),loss=score.map(t=>M-t);
for(const p of V) for(const q of V) if(p!==q){
  assert.equal(charge[p][q],charge[q][p]);
  cost[p][q]=Math.max(0,cut[p]-charge[p][q])+Math.max(0,cut[q]-charge[p][q]);
}
const budget=11*M+20*A-2*W;
assert.deepEqual([W,M,budget],[676012,103283,19349]);
assert(10*M+20*A<2*W && budget<2*A);
console.log({W,M,A,budget,minSlack:Math.min(...V.map(p=>cut[p]-2*w[p]))});

// For a partial set R, each candidate stores exactly the cost of adding it.
// Future edges cost >= 0. If even the cheapest required candidates cost too
// much we can prune. Each child takes only later elements in the CURRENT order.
const order=(a,b)=>a.price-b.price || a.site-b.site;
const visits=Array(12).fill(0);
function search(chosen,pool,left){
  const k=chosen.length, need=11-k;
  visits[k]++;
  if(!need) throw new Error('Check this affordable 11-set: '+chosen);
  if(pool.length<need) return;
  pool.sort(order);
  let floor=0;
  for(let i=0;i<need;i++) floor+=pool[i].price;
  for(let i=0;i+need<=pool.length && floor<=left;i++){
    const {site:p,price}=pool[i], next=[], rem=left-price;
    scan: for(let j=i+1;j<pool.length;j++){
      const {site:q,price:old}=pool[j];
      if(old>rem) break;
      const extra=old+cost[p][q];
      if(extra>rem) continue;
      for(const r of chosen) if(dir[p][r]===dir[p][q]) continue scan;
      next.push({site:q,price:extra});
    }
    if(next.length>=need-1) search([...chosen,p],next,rem);
    if(i+need<pool.length) floor+=pool[i+need].price-price;
  }
}
// No symmetry reduction. Every relevant set has a site p on two axial
// secants, so at least one of the following ordered triples is present.
for(const p of V){
  for(let q=x[p]*n;q<(x[p]+1)*n;q++) if(q!==p)
  for(let r=y[p];r<N;r+=n) if(r!==p){
    const left=budget-loss[p]-loss[q]-loss[r]-cost[p][q]-cost[p][r]-cost[q][r];
    if(left<0) continue;
    const pool=[];
    for(const v of V){
      if(x[v]===x[p] || y[v]===y[p] || dir[q][v]===dir[q][r]) continue;
      const price=loss[v]+cost[v][p]+cost[v][q]+cost[v][r];
      if(price<=left) pool.push({site:v,price});
    }
    search([p,q,r],pool,left);
  }
}
console.log('Search calls by depth, 3..11:',visits.slice(3).join(' '));
assert.equal(visits[3],318188);
console.log('PASS: I_26 >= 12');
