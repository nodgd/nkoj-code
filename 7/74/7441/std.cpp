#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1e6+77,mod=998244353;
int ls[N],s[N],n,cnt,q[N],nq;
ll h[N],f[N],g[N],p,invs[N],pre[N];
struct E
{
	int to,next;
}e[N*2];
void add(int u,int v)
{
	e[++cnt].to=v; e[cnt].next=ls[u]; ls[u]=cnt;
}
inline ll ny(ll x)
{
	ll ass=1;
	for(int y=mod-2; y; y>>=1,x=x*x%mod) if(y&1) ass=ass*x%mod;
	return ass;
}
inline ll calc(int s)
{
	return (p*invs[s]+1-invs[s]+mod)%mod;
}
void dfs1(int u,int fa)
{
	s[u]=1,h[u]=1;
	for(int i=ls[u]; i; i=e[i].next)
		if(e[i].to!=fa)
		{
			int v=e[i].to;
			dfs1(v,u);
			s[u]+=s[v];
			h[u]=h[u]*f[v]%mod;
		}
	f[u]=h[u]*calc(s[u])%mod;
}
ll ans;
void dfs2(int u,int fa)
{
	ans=(ans+h[u]*g[u]%mod*calc(n))%mod;
	pre[q[nq=0]=0]=1;
	for(int i=ls[u]; i; i=e[i].next)
		if(e[i].to!=fa)
		{
			int v=e[i].to;
			pre[v]=pre[q[nq]]*f[v]%mod;
			q[++nq]=v;
		}
	ll suc=1;
	for(int i=nq; i>=1; i--)
	{
		g[q[i]]=pre[q[i-1]]*suc%mod*g[u]%mod*calc(n-s[q[i]])%mod;
		suc=suc*f[q[i]]%mod;
	}
	for(int i=ls[u]; i; i=e[i].next)
		if(e[i].to!=fa)
		{
			int v=e[i].to;
			dfs2(v,u);
		}
}
int main()
{
	// freopen("treap.in","r",stdin); freopen("treap.out","w",stdout);
	scanf("%d%d",&n,&p);
	invs[1]=1;
	for(int i=2; i<=n; i++) invs[i]=(mod-mod/i)*invs[mod%i]%mod;
	for(int i=1,x,y; i<n; i++)
	{
		scanf("%d%d",&x,&y); add(x,y); add(y,x);
	}
	dfs1(1,0);
	g[1]=1; dfs2(1,0);
	ans=ans*ny(n)%mod;
	printf("%lld\n",ans);
    fprintf(stderr, "clock=%d\n", clock());
}