#include<cstdio>
#include<iostream>
#include<algorithm>
#include <ctime>
#define ll long long
using namespace std;
const int inf=0x3f3f3f3f,N=2e5+77,M=5e5+77;
ll n,m,l,tot,num,sum,ans,c[N],f[N],d[N],list[N];
struct E
{
	ll x,y,z;
}a[M];
struct node
{
	ll to,next;
}e[N];
struct tr{ ll l,r,v; }tr[100*N];
bool cmp(E a,E b) { return a.z<b.z; }
ll gf(ll x) { return f[x]==x?x:f[x]=gf(f[x]); }
void add(ll x,ll y) { e[++tot].to=y; e[tot].next=list[x]; list[x]=tot; }
ll query(ll d,ll l,ll r,ll st,ll ed)
{
	if(st>ed) return 0;
	if(l==st&&r==ed) return tr[d].v;
	ll mid=(l+r)>>1;
	if(ed<=mid) return query(tr[d].l,l,mid,st,ed);
	else if(st>mid) return query(tr[d].r,mid+1,r,st,ed);
	else return query(tr[d].l,l,mid,st,mid)+query(tr[d].r,mid+1,r,mid+1,ed);
}
void dfs(ll d,ll x,ll fa)
{
	sum+=query(d,0,inf,0,c[x]-l)+query(d,0,inf,c[x]+l,inf);
	for(ll i=list[x]; i; i=e[i].next) if(e[i].to!=fa) dfs(d,e[i].to,x);
}
void ins(ll d,ll l,ll r,ll x)
{
	if(l==r) { tr[d].v++; return; }
	ll mid=(l+r)>>1;
	if(x<=mid)
	{
		if(!tr[d].l) tr[d].l=++num;
		ins(tr[d].l,l,mid,x);
	}
	else 
	{
		if(!tr[d].r) tr[d].r=++num;
		ins(tr[d].r,mid+1,r,x);
	}
	tr[d].v=tr[tr[d].l].v+tr[tr[d].r].v;
}
void merge(ll l,ll r,ll st,ll ed)
{
	if(st==ed) 
	{
		tr[r].v+=tr[l].v; return;
	}
	ll mid=(st+ed)>>1;
	if(tr[l].l&&tr[r].l) merge(tr[l].l,tr[r].l,st,mid); else if(tr[l].l) tr[r].l=tr[l].l;
	if(tr[l].r&&tr[r].r) merge(tr[l].r,tr[r].r,mid+1,ed); else if(tr[l].r) tr[r].r=tr[l].r;
	tr[r].v=tr[tr[r].l].v+tr[tr[r].r].v;
}
int main()
{
	scanf("%lld%lld%lld",&n,&m,&l),num=n;
	for(ll i=1; i<=n; i++) scanf("%lld",&c[i]),f[i]=i,d[i]=1,ins(i,0,inf,c[i]);
	for(ll i=1; i<=m; i++) scanf("%lld%lld%lld",&a[i].x,&a[i].y,&a[i].z);
	sort(a+1,a+m+1,cmp);
	ll i=1,tot=0;
	while(tot<n-1)
	{
		ll u=gf(a[i].x),v=gf(a[i].y);
		if(u!=v)
		{
			if(d[u]>d[v]) swap(a[i].x,a[i].y),swap(u,v);
			if(!l) sum=d[u]*d[v]; else sum=0,dfs(v,u,0);
			ans+=sum*a[i].z,add(v,u),merge(u,v,0,inf);
			f[u]=v,d[v]+=d[u];d[u]=0;
			++tot;
		}
		i++;
	}
	printf("%lld\n",ans);
    fprintf(stderr, "clock=%d\n", (int) clock());
}