#include<stdio.h>
#include<iostream>
#include<algorithm>
#include<cstring>
#define N 400005
#define M 30000000
using namespace std;
int bit[22],sg[N],n,m;
bool vis[N];
int TOT,LA[N],NE[N],EN[N];
int tot,rt[N],ls[M],rs[M],si[M],lazy[M];
void Link(int x,int y)
{
	EN[++TOT]=y;NE[TOT]=LA[x];LA[x]=TOT;
	EN[++TOT]=x;NE[TOT]=LA[y];LA[y]=TOT;
}
void PD(int p,int d)
{
	if(lazy[p]&bit[d-1])swap(ls[p],rs[p]);
	if(ls[p])lazy[ls[p]]^=lazy[p];
	if(rs[p])lazy[rs[p]]^=lazy[p];
	lazy[p]=0;
}
void Ins(int &p,int k,int d)
{
	p=++tot;si[p]=1;
	if(d==0)return;
	if(k&bit[d-1])Ins(rs[p],k,d-1);
	else Ins(ls[p],k,d-1);
}
int Merge(int x,int y,int d)
{
	if(x==0||y==0)return x|y;
	if(lazy[x])PD(x,d);
	if(lazy[y])PD(y,d);
	int p=++tot;
	if(d==0)return si[p]=1,p;
	ls[p]=Merge(ls[x],ls[y],d-1);
	rs[p]=Merge(rs[x],rs[y],d-1);
	si[p]=si[ls[p]]+si[rs[p]];
	return p;
}
int Get(int p,int d)
{
	if(lazy[p])PD(p,d);
	if(d==0)return 0;
	if(si[ls[p]]<bit[d-1])return Get(ls[p],d-1);
	return Get(rs[p],d-1)|bit[d-1];
}
void dfs(int x,int fa)
{
	int i,y,tmp=0;vis[x]=1;
	for(i=LA[x];i;i=NE[i])
	{
		y=EN[i];if(y==fa)continue;
		dfs(y,x);tmp^=sg[y];
	}
	Ins(rt[x],tmp,18);
	for(i=LA[x];i;i=NE[i])
	{
		y=EN[i];if(y==fa)continue;
		lazy[rt[y]]=tmp^sg[y];
		rt[x]=Merge(rt[x],rt[y],18);
	}
	sg[x]=Get(rt[x],18);
}
void Init()
{
	fill(LA,LA+n+1,0);
	fill(vis,vis+n+1,0);
	fill(sg,sg+n+1,0);
	fill(rt,rt+n+1,0);
	fill(si,si+tot+1,0);
	fill(ls,ls+tot+1,0);
	fill(rs,rs+tot+1,0);
	fill(lazy,lazy+tot+1,0);
	tot=TOT=0;
}
void Solve()
{
	int i,j,k,x,y,ans=0;Init();
	scanf("%d%d",&n,&m);
	for(i=1;i<=m;i++)
	{
		scanf("%d%d",&x,&y);
		Link(x,y);
	}
	for(i=1;i<=n;i++)
	{
		if(vis[i])continue;
		dfs(i,0);ans^=sg[i];
	}
    printf("%d ", n);
	puts(ans?"Alice":"Bob");
}
int main(int argc, char* argv[])
{
	// freopen(argv[1], "r", stdin);
	// freopen(argv[2], "wb", stdout);
	int T;scanf("%d",&T);
	for(int i=0;i<=20;i++)bit[i]=1<<i;
	while(T--)Solve();
}