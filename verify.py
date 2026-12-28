#!/usr/bin/env python3
"""Verify explicit C4-free graphs: common-neighbour criterion.
A graph has a C4 subgraph iff some pair of vertices has >=2 common neighbours."""
import itertools, os, sys
TABLE = {50:179,51:185,52:191,53:197,54:204,55:210,56:217,57:224,
         58:226,59:228,60:230,61:235,62:242,63:246,64:254}
def check(n, edges):
    if len(set(edges)) != len(edges): return False, "duplicate edge"
    adj=[set() for _ in range(n)]
    for a,b in edges:
        if not (0<=a<n and 0<=b<n) or a==b: return False, "bad vertex/loop"
        adj[a].add(b); adj[b].add(a)
    for a,b in itertools.combinations(range(n),2):
        if len(adj[a]&adj[b])>1: return False, f"C4 via pair {(a,b)}"
    return True, "ok"
def load(path):
    t=list(map(int,open(path).read().split()))
    return t[0], t[1], [(t[i],t[i+1]) for i in range(2,len(t),2)]
def main():
    here=os.path.dirname(os.path.abspath(__file__)); ok=True
    for n,e in sorted(TABLE.items()):
        p=os.path.join(here,"graphs",f"c4_n{n}_e{e}.edges")
        nn,mm,edges=load(p)
        good,msg=check(nn,edges)
        status = good and nn==n and mm==e and len(edges)==e
        print(n,e,"PASS" if status else f"FAIL {msg} nn={nn} mm={mm} len={len(edges)}")
        ok = ok and status
    # negative controls
    n,e = 50, TABLE[50]
    _,_,edges = load(os.path.join(here,"graphs",f"c4_n{n}_e{e}.edges"))
    adj=[set() for _ in range(n)]
    for a,b in edges: adj[a].add(b); adj[b].add(a)
    # add a non-edge whose endpoints share a neighbour and each have another
    # common neighbour after adding a path: force a C4 explicitly
    bad = edges + [(0,1)] if (0,1) not in edges and (1,0) not in edges else edges+[(0,2)]
    # deterministic synthetic C4 control
    controls = [
        ("synthetic C4", 4, [(0,1),(1,2),(2,3),(3,0)]),
        ("duplicate edge", n, edges+[edges[0]]),
        ("loop", n, edges+[(0,0)]),
        ("out of range", n, edges+[(0,n)]),
    ]
    # add-edge control: find non-edge creating C4 (endpoints with >=2 common nbrs
    # is impossible in C4-free graph; instead add two edges forming C4)
    a,b = next((x,y) for x,y in itertools.combinations(range(n),2)
               if y not in adj[x] and len(adj[x]&adj[y])==1)
    c = next(iter(adj[a]&adj[b]))
    d = next(v for v in range(n) if v not in (a,b,c) and v not in adj[a] and v not in adj[b])
    controls.append(("forced C4 by two added edges", n, edges+[(a,d),(b,d)]))
    for name,nn,ee in controls:
        good,msg = check(nn,ee)
        print("negative control:",name,"REJECTED" if not good else "ERROR-ACCEPTED",msg)
        ok = ok and not good
    print("ALL PASS" if ok else "FAILURE")
    sys.exit(0 if ok else 1)
if __name__=="__main__": main()
