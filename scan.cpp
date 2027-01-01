// Reads connected graphs in graph6 (one per line, n <= 16) and decides, by retrograde analysis,
// whether two cops win the passive game (P2) and the fully active game (A2).
// Prints every graph where the two answers differ, with a flag for bipartite.
// Rules: cops choose vertices, then the robber; cops move first; in the active game every
// cop and the robber must move to a neighbour on each turn; capture = a cop and the robber
// on one vertex (also when the robber steps onto a cop).
#include <cstdio>
#include <cstring>
#include <cstdlib>
typedef unsigned int u32;
static int n; static u32 adj[16];
static u32 WC[16][16], WR[16][16];
// active=1: moves to neighbours only; active=0: may also stay
static bool twoCopsWin(int active){
  u32 mv[16]; for(int v=0;v<n;v++) mv[v]=adj[v]|(active?0u:(1u<<v));
  u32 full=(1u<<n)-1;
  for(int a=0;a<n;a++)for(int b=0;b<n;b++){WC[a][b]=(1u<<a)|(1u<<b);WR[a][b]=(1u<<a)|(1u<<b);}
  bool ch=true;
  while(ch){ ch=false;
    for(int a=0;a<n;a++)for(int b=a;b<n;b++){
      u32 w=WR[a][b]; u32 cap=(1u<<a)|(1u<<b); u32 wc=WC[a][b]|cap;
      u32 rest=full&~w;
      while(rest){int r=__builtin_ctz(rest);rest&=rest-1; if((mv[r]&~wc)==0) w|=1u<<r;}
      if(w!=WR[a][b]){WR[a][b]=WR[b][a]=w;ch=true;}
    }
    for(int a=0;a<n;a++)for(int b=a;b<n;b++){
      u32 w=WC[a][b];
      u32 ma=mv[a]; while(ma){int x=__builtin_ctz(ma);ma&=ma-1; u32 mb=mv[b]; while(mb){int y=__builtin_ctz(mb);mb&=mb-1; w|=WR[x][y];}}
      if(w!=WC[a][b]){WC[a][b]=WC[b][a]=w;ch=true;}
    }
  }
  for(int a=0;a<n;a++)for(int b=a;b<n;b++) if(WC[a][b]==full) return true;
  return false;
}
static bool bip(){ int col[16]; for(int i=0;i<n;i++)col[i]=-1; col[0]=0; int st[16],sp=0; st[sp++]=0;
  while(sp){int v=st[--sp]; for(int w=0;w<n;w++) if(adj[v]>>w&1){ if(col[w]<0){col[w]=1-col[v];st[sp++]=w;} else if(col[w]==col[v]) return false; } }
  return true; }
int main(int argc,char**argv){
  int mode=argc>1?atoi(argv[1]):0; // 0: all graphs; 1: only non-bipartite; 2: only bipartite
  char line[256]; long cnt=0,nP=0,nA=0,d1=0,d2=0;
  while(fgets(line,sizeof line,stdin)){
    n=line[0]-63; for(int i=0;i<n;i++)adj[i]=0;
    int k=0; for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int byte=line[1+k/6]-63; if(byte>>(5-k%6)&1){adj[i]|=1u<<j;adj[j]|=1u<<i;} k++; }
    bool b=bip(); if(mode==1&&b) continue; if(mode==2&&!b) continue;
    cnt++;
    bool P=twoCopsWin(0), A=twoCopsWin(1);
    nP+=P; nA+=A;
    if(P!=A){ line[strcspn(line,"\n")]=0; printf("%s n=%d bip=%d P2=%d A2=%d\n",line,n,(int)b,(int)P,(int)A); if(P)d1++; else d2++; fflush(stdout);}
  }
  printf("# graphs=%ld P2=%ld A2=%ld P2notA2=%ld A2notP2=%ld\n",cnt,nP,nA,d1,d2);
}
