#include<iostream>
#include<cstdio>
#include<cstring>
#include<queue>
#include<algorithm>
#define mp make_pair
#define int long long
#define N 400005
#define INF 1e15
using namespace std;
int read()
{
	int x=0,f=1;char ch=getchar();
	while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
	while(ch>='0'&&ch<='9'){x=(x<<3)+(x<<1)+(ch^48);ch=getchar();}
	return x*f;
}
int n,m,k,v[N],w[N],head[N],nxt[N],cnt,p[N],tot,ans[N],dist[N],vis[N],lx;
struct node{int u,v,w;}e[N];
int cmp(node a,node b){return a.w<b.w;}
void add(int a,int b,int c)
{
	v[++cnt]=b;
	w[cnt]=c;
	nxt[cnt]=head[a];
	head[a]=cnt;
}
void dij(int S)
{
	priority_queue<pair<int,int>,vector<pair<int,int> >,greater<pair<int,int> > >q;
	for(int i=1;i<=tot;i++)dist[p[i]]=INF,vis[p[i]]=0;
	q.push(mp(0,S));dist[S]=0;
	while(!q.empty())
	{
		int c=q.top().second;q.pop();
		if(vis[c])continue;vis[c]=1;
		for(int i=head[c];i;i=nxt[i])
		{
			if(dist[v[i]]>dist[c]+w[i])
			{
				dist[v[i]]=dist[c]+w[i];
				q.push(mp(dist[v[i]],v[i]));
			}
		}
	}
	for(int i=1;i<=tot;i++)if(dist[p[i]]&&dist[p[i]]!=INF)ans[++lx]=dist[p[i]];
}
signed main()
{
	n=read();m=read();k=read();
	for(int i=1;i<=m;i++){e[i].u=read();e[i].v=read();e[i].w=read();}
	sort(e+1,e+1+m,cmp);
	for(int i=1;i<=min(k,m);i++)
	{
		add(e[i].u,e[i].v,e[i].w);
		add(e[i].v,e[i].u,e[i].w);
		p[++tot]=e[i].u;p[++tot]=e[i].v;
	}
	sort(p+1,p+1+tot);tot=unique(p+1,p+1+tot)-p-1;
//	for(int i=1;i<=tot;i++)printf("%lld ",p[i]);
//	puts("");
	for(int i=1;i<=tot;i++)dij(p[i]);
	sort(ans+1,ans+lx+1);
//	cout<<lx<<endl;
//	for(int i=1;i<=lx;i++)printf("%lld ",ans[i]);
//	puts("");
	printf("%lld\n",ans[k*2]);
	return 0;
}