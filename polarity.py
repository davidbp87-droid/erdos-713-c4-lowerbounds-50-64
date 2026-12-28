import itertools,sys
q=int(sys.argv[1])
# projective points normalized representatives over Fq (q prime)
pts=[]
for v in itertools.product(range(q),repeat=3):
 if v==(0,0,0):continue
 # normalize first nonzero to1
 for c in v:
  if c:
   inv=pow(c,-1,q);w=tuple(x*inv%q for x in v);break
 if w not in pts:pts.append(w)
edges=[]
for i,p in enumerate(pts):
 for j in range(i+1,len(pts)):
  if sum(p[k]*pts[j][k] for k in range(3))%q==0:edges.append((i,j))
print(len(pts),len(edges),file=sys.stderr)
with open(sys.argv[2],'w') as f:
 f.write(f'{len(pts)} {len(edges)}\n')
 for a,b in edges:f.write(f'{a} {b}\n')
