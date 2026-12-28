# GF(8)=F2[x]/(x^3+x+1)
def mul(a,b):
 r=0
 while b:
  if b&1:r^=a
  b>>=1;a<<=1
  if a&8:a^=0b1011
 return r
def inv(a):
 for b in range(1,8):
  if mul(a,b)==1:return b
pts=[]
for x in range(8):
 for y in range(8):
  for z in range(8):
   if x==y==z==0:continue
   v=(x,y,z)
   for c in v:
    if c:
     i=inv(c);w=tuple(mul(t,i) for t in v);break
   if w not in pts:pts.append(w)
edges=[]
for i,p in enumerate(pts):
 for j in range(i+1,len(pts)):
  s=0
  for k in range(3):s^=mul(p[k],pts[j][k])
  if s==0:edges.append((i,j))
print(len(pts),len(edges))
deg=[0]*len(pts)
for a,b in edges:deg[a]+=1;deg[b]+=1
print({d:deg.count(d) for d in set(deg)},[i for i,d in enumerate(deg) if d==8])
with open('polarity8.edges','w') as f:
 f.write(f'{len(pts)} {len(edges)}\n')
 for a,b in edges:f.write(f'{a} {b}\n')
# delete 9 absolute -> n64
abspts=[i for i,d in enumerate(deg) if d==8]
keep=[i for i in range(len(pts)) if i not in set(abspts)];mp={v:i for i,v in enumerate(keep)}
ee=[(mp[a],mp[b]) for a,b in edges if a in mp and b in mp]
print('n64',len(ee))
with open('seed_c4_n64_q8.edges','w') as f:
 f.write(f'64 {len(ee)}\n')
 for a,b in ee:f.write(f'{a} {b}\n')
