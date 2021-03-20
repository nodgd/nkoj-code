#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
#include<queue>
#include<ctime>

#define maxn 200005

using namespace std;

inline int getint()
{
	int num=0,flag=1;char c;
	while((c=getchar())<'0'||c>'9')if(c=='-')flag=-1;
	while(c>='0'&&c<='9')num=num*10+c-48,c=getchar();
	return num*flag;
}

int n,Q;
int fir[maxn],nxt[maxn<<1],to[maxn<<1],len[maxn<<1],cnt;
int pos[maxn],cur;
int V[maxn],rt[maxn],p[maxn];
long long ans,ss[maxn],dis[maxn],sd[maxn];
int dpt[maxn],fa[maxn],sz[maxn],tp[maxn],son[maxn];
struct node{
	int lc,rc,s;long long v;
}T[maxn*100];int tot;

inline void newnode(int u,int v,int w)
{to[++cnt]=v,nxt[cnt]=fir[u],fir[u]=cnt,len[cnt]=w;}

inline void dfs1(int u)
{
	sz[u]=1;
	for(int i=fir[u];i;i=nxt[i])if(to[i]!=fa[u])
	{
		fa[to[i]]=u,dpt[to[i]]=dpt[u]+1;
		V[to[i]]=len[i],dis[to[i]]=dis[u]+len[i];
		dfs1(to[i]),sz[u]+=sz[to[i]];
		if(sz[son[u]]<sz[to[i]])son[u]=to[i];
	}
}

inline void dfs2(int u,int ac)
{
	tp[u]=ac;pos[u]=++cur;
	if(son[u])dfs2(son[u],ac);
	for(int i=fir[u];i;i=nxt[i])if(to[i]!=fa[u]&&to[i]!=son[u])dfs2(to[i],to[i]);
}

inline void insert(int &now,int l,int r,int ql,int qr)
{
	T[++tot]=T[now],now=tot;
	if(l==ql&&r==qr){T[now].s++;return;}
	T[now].v+=ss[qr]-ss[ql-1];
	int mid=(l+r)>>1;
	if(qr<=mid)insert(T[now].lc,l,mid,ql,qr);
	else if(ql>mid)insert(T[now].rc,mid+1,r,ql,qr);
	else insert(T[now].lc,l,mid,ql,mid),insert(T[now].rc,mid+1,r,mid+1,qr);
}

inline long long query(int now,int l,int r,int ql,int qr)
{
	long long res=(ss[qr]-ss[ql-1])*T[now].s;
	if(l==ql&&r==qr)return res+T[now].v;
	int mid=(l+r)>>1;
	if(qr<=mid)return res+query(T[now].lc,l,mid,ql,qr);
	else if(ql>mid)return res+query(T[now].rc,mid+1,r,ql,qr);
	else return res+query(T[now].lc,l,mid,ql,mid)+query(T[now].rc,mid+1,r,mid+1,qr);
}

inline void solve(int u)
{
	rt[u]=rt[fa[u]];int t=p[u];sd[u]=sd[fa[u]]+dis[t];
	while(t)insert(rt[u],1,n,pos[tp[t]],pos[t]),t=fa[tp[t]];
	for(int i=fir[u];i;i=nxt[i])if(to[i]!=fa[u])solve(to[i]);
}

inline long long getans(int u,int k)
{
	long long res=dis[k]*dpt[u]+sd[u];
	while(k)res-=query(rt[u],1,n,pos[tp[k]],pos[k])*2,k=fa[tp[k]];
	return res;
}

inline int LCA(int u,int v)
{
	while(tp[u]!=tp[v])
	{
		if(dpt[tp[u]]<dpt[tp[v]])swap(u,v);
		u=fa[tp[u]];
	}
	return dpt[u]<dpt[v]?u:v;
}

int main()
{
	int type=getint();n=getint(),Q=getint();
	for(int i=1;i<n;i++)
	{
		int u=getint(),v=getint(),w=getint();
		newnode(u,v,w),newnode(v,u,w);
	}
	for(int i=1;i<=n;i++)p[i]=getint();
	dpt[1]=1;dfs1(1),dfs2(1,1);
	for(int i=1;i<=n;i++)ss[pos[i]]=V[i];
	for(int i=1;i<=n;i++)ss[i]+=ss[i-1];
	solve(1);
	while(Q--)
	{
		int u=getint()^(ans*type),v=getint()^(ans*type),k=getint()^(ans*type),t=LCA(u,v);
		printf("%lld\n",ans=getans(u,k)+getans(v,k)-getans(t,k)-getans(fa[t],k));
	}
	fprintf(stderr, "clock=%d\n", clock());
}