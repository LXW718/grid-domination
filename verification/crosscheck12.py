"""Usage: python crosscheck12.py with the two input files beside this script.
A second computation of all 28 witnesses by walking each primitive step.
The positive control runs separately in audits.mjs.
"""
import json, math, itertools, collections
from pathlib import Path
base=Path(__file__).resolve().parent
data=json.loads((base/'cases.json').read_text(encoding='utf-8'))
def check(t):
    if not t: raise RuntimeError('cross-check failed')
check(set(data)==set(map(str,range(13,41))))
for n in range(13,41):
    P=list(map(tuple,data[str(n)])); S=set(P)
    G=set(itertools.product(range(1,n+1),repeat=2))
    check(len(P)==len(S) and S<=G)
    hits=collections.Counter(dict.fromkeys(G-S,0))
    for (x,y),(a,b) in itertools.combinations(P,2):
        g=math.gcd(a-x,b-y)
        for sign in [-1,1]:
            dx,dy=sign*(a-x)//g,sign*(b-y)//g
            u,v=x+dx,y+dy
            while (u,v) in G:
                if (u,v) in S:check((u,v)==(a,b))
                else:hits[u,v]+=1
                u+=dx;v+=dy
    check(min(hits.values())>0)
    if n==26:
        check(len(P)==22 and {(27-x,27-y) for x,y in S}==S)
        check(dict(collections.Counter(hits.values()))==dict(enumerate([184,224,134,68,28,14,2],1)))
        print('26 by 26 histogram:',sorted(collections.Counter(hits.values()).items()),flush=True)
print('PASS: 28 constructions by primitive-step walks',flush=True)
