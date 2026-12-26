// Also runnable directly with Node.js 18+, g++ and Python 3.
import {execFileSync} from 'node:child_process';
import {mkdtempSync,readFileSync,rmSync} from 'node:fs';
import {tmpdir} from 'node:os';
import {join} from 'node:path';
import {fileURLToPath} from 'node:url';
import assert from 'node:assert/strict';
const dir=fileURLToPath(new URL('.',import.meta.url));
const temp=mkdtempSync(join(tmpdir(),'grid-audit-'));
const weights=readFileSync(join(dir,'weights26.txt'),'utf8').trim()+'\n';
const win=process.platform==='win32';
try {
  for(const name of ['audit26','pivot12']){
    const exe=join(temp,name+(win?'.exe':''));
    execFileSync('g++',['-O3','-std=c++17',join(dir,name+'.cpp'),'-o',exe],{stdio:'inherit'});
    const output=execFileSync(exe,[],{input:weights,encoding:'utf8'});
    process.stdout.write(output);
    assert(output.includes('PASS:'));
    if(name==='pivot12'){
      const data=JSON.parse(readFileSync(join(dir,'cases.json'),'utf8'));
      const test=data[26].slice(0,11).map(([x,y])=>(x-1)*26+y-1);
      const result=execFileSync(exe,['--control'],{input:weights+test.join(' ')+'\n',encoding:'utf8'});
      assert(result.includes('FOUND CONTROL'));
      console.log('PASS: pivot positive control (relaxed budget only).');
    }
  }
  execFileSync(process.env.PYTHON || (win?'python':'python3'),[join(dir,'crosscheck12.py')],{stdio:'inherit'});
} finally {
  rmSync(temp,{recursive:true,force:true,maxRetries:3});
}
