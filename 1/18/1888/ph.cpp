#include<stdio.h>
#include<cstring>
#include<cmath>
#include<algorithm>
#include<queue>
using namespace std;
typedef long long LL;
const int maxn=50000+5;
const LL INF=0xfffffffffffffff;
struct node{
  int id;LL dist;
  node(int id=0,LL dist=0):id(id),dist(dist){};
  bool operator<(node rhs)const{return dist<rhs.dist;}
};
node srest[maxn],sdist[maxn];int restot,distot;
node reg[maxn];
int arm[maxn],n,m;
bool armed[maxn],vis[maxn];
LL l=0,r=0,ans=-1;

template<typename Tp>
class tree{
private:
  struct edge{
    int to,next;Tp len;
    edge(int to=0,int next=0,Tp len=0):to(to),next(next),len(len){};
  };
  int n;
  edge edges[maxn*2];int edgtot;
  int now[maxn];
  int dep[maxn],fa[maxn][25],from[maxn];Tp dist[maxn][25];
public:
  void init(int n){
    this->n=n;
    memset(now,0,sizeof(now));
    edgtot=0;
  }
  void insert(int u,int v,Tp w){
    edges[++edgtot]=edge(v,now[u],w),now[u]=edgtot;
    edges[++edgtot]=edge(u,now[v],w),now[v]=edgtot;
  }
  void dfs(int u,Tp clen){
    dep[u]=dep[fa[u][0]]+1;
    int k=ceil(log2(dep[u]));
    for(int i=1;i<=k;i++){
      fa[u][i]=fa[fa[u][i-1]][i-1];
      dist[u][i]=dist[u][i-1]+dist[fa[u][i-1]][i-1];
    }
    for(int i=now[u];i;i=edges[i].next){
      int v=edges[i].to;
      if(v!=fa[u][0]){
        fa[v][0]=u,from[v]=i,dist[v][0]=edges[i].len;
        dfs(v,clen+edges[i].len);
      }
    }
    r=max(r,clen);
  }

  bool findarmed(int u){
    if(armed[u])return 1;
    bool isleaf=1;armed[u]=1;
    for(int i=now[u];i;i=edges[i].next){
      int v=edges[i].to;
      if(v!=fa[u][0]){
        isleaf=0;
        if(!findarmed(v))armed[u]=0;
      }
    }
    if(isleaf)armed[u]=0;
    return armed[u];
  }
  bool judge(Tp mid){
    restot=distot=0;
    for(int i=1;i<=n;i++)armed[i]=0,reg[i].dist=INF;
    for(int i=1;i<=m;i++){
      int s=ceil(log2(n)),t=arm[i];
      LL cdist=0;vis[i]=0;
      for(int j=s;j>=0;j--)
        if(fa[t][j]>1&&cdist+dist[t][j]<=mid)
          cdist+=dist[t][j],t=fa[t][j];
      if(fa[t][0]==1&&cdist+dist[t][0]<=mid){
        srest[++restot]=node(i,mid-cdist-dist[t][0]);
        if(srest[restot]<reg[t])reg[t]=srest[restot];
      }
      else armed[t]=1;
    }
    if(findarmed(1))return 1;
    for(int i=now[1];i;i=edges[i].next){
      int v=edges[i].to;
      if(!armed[v])sdist[++distot]=node(v,edges[i].len);
    }
    if(restot<distot)return 0;
    sort(srest+1,srest+1+restot);
    sort(sdist+1,sdist+1+distot);
    for(int i=distot,j=restot;i>=1;i--){
      if(reg[sdist[i].id].dist<INF&&!vis[reg[sdist[i].id].id]){
        vis[reg[sdist[i].id].id]=1;
        continue;
      }
      while(j&&(vis[srest[j].id]||srest[j]<sdist[i]))j--;
      if(!j)return 0;
      vis[srest[j].id]=1;
    }
    return 1;
  }
};
tree<LL> dt;

int main_main(){
  scanf("%d",&n);
  dt.init(n);
  for(int i=1;i<n;i++){
    int u,v;LL w;
    scanf("%d%d%lld",&u,&v,&w);
    dt.insert(u,v,w);
  }
  dt.dfs(1,0);r*=2;
  scanf("%d",&m);
  for(int i=1;i<=m;i++)scanf("%d",&arm[i]);
  while(l<=r){
    LL mid=l+r>>1;
    if(dt.judge(mid))r=mid-1,ans=mid;
    else l=mid+1;
  }
  printf("%lld\n",ans);
  return 0;
}

const int main_stack=16;
char my_stack[128<<20];
int main(){
  __asm__("movl %%esp, (%%eax);\n"::"a"(my_stack):"memory");
  __asm__("movl %%eax, %%esp;\n"::"a"(my_stack+sizeof(my_stack)-main_stack):"%esp");
  main_main();
  __asm__("movl (%%eax), %%esp;\n"::"a"(my_stack):"%esp");
  return 0;
}