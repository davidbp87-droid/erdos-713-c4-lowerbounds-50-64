#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <time.h>
int n,L;uint64_t adj[64];int E;long cycles;uint64_t rngs;
uint64_t rnd(){rngs^=rngs<<13;rngs^=rngs>>7;rngs^=rngs<<17;return rngs;}
double rndd(){return (rnd()>>11)*(1.0/9007199254740992.0);}
long paths_uv(int u,int v){
 if(L==4){long t=0;uint64_t aa=adj[u]&~(1ULL<<v);
  while(aa){int a=__builtin_ctzll(aa);aa&=aa-1;t+=__builtin_popcountll(adj[a]&adj[v]&~(1ULL<<u));}return t;}
 // L=6
 long tot=0;uint64_t Nu=adj[u],Nv=adj[v];
 uint64_t aa=Nu;
 while(aa){int a=__builtin_ctzll(aa);aa&=aa-1;if(a==v)continue;
  uint64_t dd=Nv;
  while(dd){int d=__builtin_ctzll(dd);dd&=dd-1;if(d==u||d==a)continue;
   uint64_t forb=(1ULL<<u)|(1ULL<<v)|(1ULL<<a)|(1ULL<<d);
   uint64_t bb=adj[a]&~forb;
   while(bb){int b=__builtin_ctzll(bb);bb&=bb-1;
    tot+=__builtin_popcountll(adj[b]&adj[d]&~forb&(1ULL<<b?~0ULL:~0ULL));
    // c=b excluded since no loops adj[b] not contain b; c in adj[d]
   }
  }
 }
 return tot;
}
void flip(int u,int v){int pr=(adj[u]>>v)&1;long p=paths_uv(u,v);
 if(pr){adj[u]&=~(1ULL<<v);adj[v]&=~(1ULL<<u);E--;cycles-=p;}
 else{adj[u]|=1ULL<<v;adj[v]|=1ULL<<u;E++;cycles+=p;}}
void save(const char*fn){FILE*o=fopen(fn,"w");fprintf(o,"%d %d\n",n,E);
 for(int a=0;a<n;a++)for(int b=a+1;b<n;b++)if(adj[a]>>b&1)fprintf(o,"%d %d\n",a,b);fclose(o);}
int P[64][64];
int main(int argc,char**argv){
 L=atoi(argv[1]);double secs=atof(argv[2]);rngs=strtoull(argv[3],0,10)|1;
 double T0=atof(argv[4]),T1=atof(argv[5]);int targetE=atoi(argv[6]);
 FILE*f=fopen(argv[7],"r");int m;if(fscanf(f,"%d %d",&n,&m)!=2)return 1;
 for(int i=0;i<m;i++){int u,v;if(fscanf(f,"%d %d",&u,&v)!=2)return 1;adj[u]|=1ULL<<v;adj[v]|=1ULL<<u;}
 fclose(f);E=m;cycles=0;
 {long s=0;for(int u=0;u<n;u++)for(int v=u+1;v<n;v++)if(adj[u]>>v&1)s+=paths_uv(u,v);cycles=s/L;}
 printf("start n=%d E=%d cycles=%ld target=%d\n",n,E,cycles,targetE);fflush(stdout);
 while(E<targetE){ // add cheapest
  int bu=-1,bv=-1,bp=1<<30;
  for(int u=0;u<n;u++)for(int v=u+1;v<n;v++)if(!(adj[u]>>v&1)){int p=paths_uv(u,v);if(p<bp){bp=p;bu=u;bv=v;}}
  flip(bu,bv);printf("add %d-%d p=%d cycles=%ld\n",bu,bv,bp,cycles);
 }
 long bestC=cycles;uint64_t bestadj[64];memcpy(bestadj,adj,sizeof adj);save(argv[8]);
 struct timespec ts0;clock_gettime(CLOCK_MONOTONIC,&ts0);
 long iter=0,acc=0;double frac=0,el=0;long lastImprove=0;
 int tabu[64][64]={0};
 while(1){
  if((iter&0x3FF)==0){struct timespec ts;clock_gettime(CLOCK_MONOTONIC,&ts);
   el=(ts.tv_sec-ts0.tv_sec)+(ts.tv_nsec-ts0.tv_nsec)/1e9;frac=el/secs;if(el>secs)break;
   if((iter&0x3FFFF)==0)printf("t=%.1f iter=%ld cycles=%ld bestC=%ld acc=%ld\n",el,iter,cycles,bestC,acc),fflush(stdout);}
  iter++;double T=T0*pow(T1/T0,frac);
  for(int u=0;u<n;u++)for(int v=u+1;v<n;v++)P[u][v]=P[v][u]=paths_uv(u,v);
  // candidate removals: edges with P>0, sample weighted by P+1 ; additions absent small P
  int ru=-1,rv=-1,au=-1,av=-1;
  // choose removal: random among top? sample 30 edges pick max P
  int bestp=-1;
  for(int s=0;s<40;s++){int u=rnd()%n;uint64_t nb=adj[u];if(!nb)continue;int k=rnd()%__builtin_popcountll(nb);while(k--)nb&=nb-1;int v=__builtin_ctzll(nb);
   if(P[u][v]>bestp){bestp=P[u][v];ru=u;rv=v;}}
  int bestq=1<<30;
  for(int s=0;s<80;s++){int u=rnd()%n,v=rnd()%n;if(u==v||(adj[u]>>v&1))continue;
   if(P[u][v]<bestq){bestq=P[u][v];au=u;av=v;}}
  if(ru<0||au<0)continue;
  if(tabu[ru][rv]>iter && cycles-bestp+bestq>=bestC) continue;
  long oldC=cycles;flip(ru,rv);flip(au,av);long d=cycles-oldC;
  if(d<=0||rndd()<exp(-d/T)){acc++;tabu[au][av]=iter+200;tabu[ru][rv]=iter+200;
   if(cycles<bestC){bestC=cycles;memcpy(bestadj,adj,sizeof adj);lastImprove=iter;
    printf("NEW bestC=%ld iter=%ld t=%.1f\n",bestC,iter,el);fflush(stdout);save(argv[8]);
    if(bestC==0){printf("FOUND E=%d\n",E);return 0;}}
  }else{flip(au,av);flip(ru,rv);}
  if(iter-lastImprove>200000){ // restart best perturb 6 swaps
   memcpy(adj,bestadj,sizeof adj);E=targetE;cycles=bestC;lastImprove=iter;
   for(int i=0;i<6;i++){int u=rnd()%n,v=rnd()%n,a=rnd()%n,b=rnd()%n;
    if(u!=v&&(adj[u]>>v&1))flip(u,v);
    if(a!=b&&!(adj[a]>>b&1)&&E<targetE)flip(a,b);
    while(E<targetE){int x=rnd()%n,y=rnd()%n;if(x!=y&&!(adj[x]>>y&1))flip(x,y);}
    while(E>targetE){int x=rnd()%n,y=rnd()%n;if(x!=y&&(adj[x]>>y&1))flip(x,y);}}
   printf("restart iter=%ld cycles=%ld bestC=%ld\n",iter,cycles,bestC);fflush(stdout);
  }
 }
 printf("done iter=%ld bestC=%ld cycles=%ld acc=%ld\n",iter,bestC,cycles,acc);return 0;
}
