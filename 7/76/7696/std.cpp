#include<cstdio>
#include<cstring>
#include<algorithm>
#include<ctime>
#define RI register int
#define CI const int&
using namespace std;
const int N=100105;
struct edge
{
	int to,nxt;
}; int n,m,x,y,kp[N],tot,idx,dis[205][N],dep[N],L[N],R[N],cnt,ans=1e9;
struct interval
{
	int l,r;
	inline interval(CI L=0,CI R=0) { l=L; r=R; }
	friend inline bool operator < (const interval& A,const interval& B)
	{
		return A.l!=B.l?A.l<B.l:A.r<B.r;
	}
}t[N];
#define to e[i].to
namespace T //Tree
{
	const int P=18;
	edge e[N<<1]; int head[N],cnt,anc[N][P];
	inline void addedge(CI x,CI y)
	{
		e[++cnt]=(edge){y,head[x]}; head[x]=cnt;
		e[++cnt]=(edge){x,head[y]}; head[y]=cnt;
	}
	inline void DFS(CI now=1,CI fa=0)
	{
		RI i; L[now]=++idx; dep[now]=dep[fa]+1; anc[now][0]=fa;
		for (i=0;i<P-1;++i) if (anc[now][i])
		anc[now][i+1]=anc[anc[now][i]][i]; else break;
		for (i=head[now];i;i=e[i].nxt) if (to!=fa) DFS(to,now); R[now]=idx;
	}
	inline int jump(int x,CI y)
	{
		for (RI i=0;i<P;++i) if ((y>>i)&1) x=anc[x][i]; return x;
	}
};
namespace G //Graph
{
	edge e[N<<1]; int head[N],cnt,q[N],pre[N]; bool vis[N];
	inline void addedge(CI x,CI y)
	{
		e[++cnt]=(edge){y,head[x]}; head[x]=cnt;
		e[++cnt]=(edge){x,head[y]}; head[y]=cnt;
	}
	inline void build(void)
	{
		RI H=0,T=1,i; q[1]=vis[1]=1; while (H<T)
		{
			int now=q[++H]; for (i=head[now];i;i=e[i].nxt)
			if (!vis[to]) T::addedge(now,to),vis[to]=1,pre[to]=now,q[++T]=to;
			else if (to!=pre[now]) kp[++tot]=now,kp[++tot]=to;
		}
	}
	inline void BFS(int *dist,CI st)
	{
		RI H=0,T=1,i; memset(vis,0,sizeof(vis)); vis[q[1]=st]=1; dist[st]=0; while (H<T)
		{
			int now=q[++H]; for (i=head[now];i;i=e[i].nxt)
			if (!vis[to]) vis[to]=1,dist[to]=dist[now]+1,q[++T]=to;
		}
	}
};
#undef to
inline int calc(int ret=0)
{
	sort(t+1,t+cnt+1); int mr=0; for (RI i=1;i<=cnt;++i)
	{
		if (t[i].l<=mr) { if (t[i].r>mr) ret+=t[i].r-mr; }
		else ret+=t[i].r-t[i].l+1; mr=max(mr,t[i].r);
	}
	return ret;
}
int main(int argc, char* argv[])
{
    if (argc == 3) {
        freopen(argv[1],"r",stdin); 
        freopen(argv[2],"wb",stdout);
    }
	RI i,j; for (scanf("%d%d",&n,&m),i=1;i<=m;++i) scanf("%d%d",&x,&y),G::addedge(x,y);
	G::build(); T::DFS(); sort(kp+1,kp+tot+1); tot=unique(kp+1,kp+tot+1)-kp-1;
	for (i=1;i<=tot;++i) G::BFS(dis[i],kp[i]); for (i=2;i<=n;++i)
	{
		int tp=T::jump(i,dep[i]-dep[1]>>1); t[cnt=1]=interval(L[tp],R[tp]);
		for (j=1;j<=tot;++j) if (dis[j][i]<=dis[j][1])
		tp=T::jump(kp[j],dis[j][1]-dis[j][i]>>1),t[++cnt]=interval(L[tp],R[tp]);
		ans=min(ans,n-calc());
	}
    fprintf(stderr, "clock=%d ans=%d\n", clock(), ans);
	return printf("%d\n",ans),0;
}
