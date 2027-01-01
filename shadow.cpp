// Reads connected graphs H in graph6 (n <= 16). For each non-bipartite H decides
//   D  = H is dismantlable (one passive cop wins),
//   P2 = two passive cops win on H,
//   S2 = two cops win the sneaky-active game on H: everybody must move along an edge, a cop captures
//        only by moving along an edge onto the robber's vertex, sharing a vertex is no capture
//        (this is the fully active game on a t-blowup of H with t >= 3, seen in H).
// Prints H when D = 0, P2 = 1, S2 = 0.
#include <cstdio>
#include <cstring>
#include <cstdlib>
typedef unsigned int u32;
static int n; static u32 adj[16];
static u32 WC[16][16], WR[16][16];
static bool twoCopsWin(int shadow){
  u32 mv[16]; for(int v=0;v<n;v++) mv[v]=adj[v]|(shadow?0u:(1u<<v));
  u32 full=(1u<<n)-1;
  for(int a=0;a<n;a++)for(int b=0;b<n;b++){
    if(shadow){WC[a][b]=adj[a]|adj[b];WR[a][b]=0;}
    else {WC[a][b]=(1u<<a)|(1u<<b);WR[a][b]=(1u<<a)|(1u<<b);} }
  bool ch=true;
  while(ch){ ch=false;
    for(int a=0;a<n;a++)for(int b=a;b<n;b++){
      u32 w=WR[a][b]; u32 wc=WC[a][b]|(shadow?0u:((1u<<a)|(1u<<b)));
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
static bool dismantlable(){ u32 alive=(1u<<n)-1; int left=n; bool ch=true;
  while(ch&&left>1){ ch=false;
    for(int u=0;u<n&&!ch;u++) if(alive>>u&1) for(int v=0;v<n;v++) if(v!=u&&(alive>>v&1)&&(adj[u]>>v&1)){
      u32 Nu=(adj[u]|(1u<<u))&alive, Nv=(adj[v]|(1u<<v))&alive;
      if((Nu&~Nv)==0){alive&=~(1u<<u);left--;ch=true;break;} } }
  return left==1; }
int main(){
  char line[256]; long cnt=0,found=0;
  while(fgets(line,sizeof line,stdin)){
    n=line[0]-63; for(int i=0;i<n;i++)adj[i]=0;
    int k=0; for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int byte=line[1+k/6]-63; if(byte>>(5-k%6)&1){adj[i]|=1u<<j;adj[j]|=1u<<i;} k++; }
    if(bip()) continue; cnt++;
    if(dismantlable()) continue;
    if(twoCopsWin(1)) continue;
    if(!twoCopsWin(0)) continue;
    found++; line[strcspn(line,"\n")]=0; int m=0; for(int i=0;i<n;i++)m+=__builtin_popcount(adj[i]);
    printf("%s n=%d m=%d\n",line,n,m/2); fflush(stdout);
  }
  printf("# nonbipartite=%ld found=%ld\n",cnt,found);
}
