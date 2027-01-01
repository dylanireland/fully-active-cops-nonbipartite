// Independent check in C++. Builds H = Km box Kn (vertices (i,j), adjacent when they differ
// in exactly one coordinate) and its t-blowup G (t independent copies of every vertex, copies of
// adjacent vertices all adjacent). Solves cops and robber by plain retrograde analysis over
// explicit states (ordered cop tuple, robber, side to move), no bit tricks.
// usage: check m n t k mode  mode 0 = passive game on G, 1 = fully active game on G,
//                            2 = sneaky-active game on H (t ignored)
// prints whether k cops win.
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;
int n,k,mode; vector<vector<int> > mv; vector<vector<char> > A;
int main(int argc,char**argv){
  if(argc<6){puts("usage: check m n t k mode");return 2;} int a=atoi(argv[1]),b=atoi(argv[2]),t=atoi(argv[3]); k=atoi(argv[4]); mode=atoi(argv[5]); if(mode==2)t=1;
  n=a*b*t; A.assign(n,vector<char>(n,0));
  for(int u=0;u<n;u++)for(int v=0;v<n;v++){ int x=u/t,y=v/t; int i1=x/b,j1=x%b,i2=y/b,j2=y%b;
    if((i1==i2)!=(j1==j2)) A[u][v]=1; }
  mv.assign(n,vector<int>());
  for(int u=0;u<n;u++){ if(mode==0) mv[u].push_back(u); for(int v=0;v<n;v++) if(A[u][v]) mv[u].push_back(v); }
  long T=1; for(int i=0;i<k;i++)T*=n;
  vector<char> WC(T*n,0), WR(T*n,0);
  vector<int> c(k);
  for(long s=0;s<T;s++){ long x=s; for(int i=0;i<k;i++){c[i]=x%n;x/=n;}
    for(int r=0;r<n;r++){ bool w=false;
      for(int i=0;i<k;i++){ if(mode==2){ if(A[c[i]][r]) w=true; } else if(c[i]==r) w=true; }
      if(w){ WC[s*n+r]=1; if(mode!=2) WR[s*n+r]=1; } } }
  bool ch=true; int rounds=0;
  vector<int> idx(k);
  while(ch){ ch=false; rounds++;
    for(long s=0;s<T;s++) for(int r=0;r<n;r++) if(!WR[s*n+r]){
      bool all=true; for(size_t q=0;q<mv[r].size();q++) if(!WC[s*n+mv[r][q]]){all=false;break;}
      if(all){WR[s*n+r]=1;ch=true;} }
    for(long s=0;s<T;s++){ long x=s; for(int i=0;i<k;i++){c[i]=x%n;x/=n;}
      for(int i=0;i<k;i++)idx[i]=0;
      // enumerate all joint cop moves once, collect the union of won robber positions
      vector<char> got(n,0);
      while(true){ long s2=0,mul=1; for(int i=0;i<k;i++){s2+=mul*mv[c[i]][idx[i]];mul*=n;}
        for(int r=0;r<n;r++) if(WR[s2*n+r]) got[r]=1;
        int i=0; while(i<k){ if(++idx[i]<(int)mv[c[i]].size())break; idx[i]=0;i++; } if(i==k)break; }
      for(int r=0;r<n;r++) if(got[r]&&!WC[s*n+r]){WC[s*n+r]=1;ch=true;} }
  }
  bool win=false; long ws=-1;
  for(long s=0;s<T&&!win;s++){ bool all=true; for(int r=0;r<n;r++) if(!WC[s*n+r]){all=false;break;} if(all){win=true;ws=s;} }
  const char*nm[3]={"passive game on the blowup","fully active game on the blowup","sneaky-active game on H"};
  printf("m=%d n=%d t=%d vertices=%d cops=%d %s: cops %s (rounds %d",a,b,t,n,k,nm[mode],win?"WIN":"LOSE",rounds);
  if(win){ printf(", start"); long x=ws; for(int i=0;i<k;i++){printf(" %ld",x%n);x/=n;} }
  printf(")\n");
}
