#!/usr/bin/env python3
"""Independent second implementation: enumerate all 4-vertex subsets and
all 3 distinct 4-cycles on each; reject if all 4 cycle edges present."""
import itertools, os, sys
TABLE = {50:179,51:185,52:191,53:197,54:204,55:210,56:217,57:224,
         58:226,59:228,60:230,61:235,62:242,63:246,64:254}
here=os.path.dirname(os.path.abspath(__file__)); ok=True
for n,e in sorted(TABLE.items()):
    t=list(map(int,open(os.path.join(here,"graphs",f"c4_n{n}_e{e}.edges")).read().split()))
    edges=set()
    for i in range(2,len(t),2):
        a,b=t[i],t[i+1]; edges.add((min(a,b),max(a,b)))
    def has(a,b): return (min(a,b),max(a,b)) in edges
    c4=0
    for w,x,y,z in itertools.combinations(range(n),4):
        for cyc in [(w,x,y,z),(w,x,z,y),(w,y,x,z)]:
            if all(has(cyc[i],cyc[(i+1)%4]) for i in range(4)): c4+=1
    status = (t[0]==n and t[1]==e and len(edges)==e and c4==0)
    print(n,e,"C4subgraphs",c4,"PASS" if status else "FAIL")
    ok = ok and status
print("ALL PASS" if ok else "FAILURE"); sys.exit(0 if ok else 1)
