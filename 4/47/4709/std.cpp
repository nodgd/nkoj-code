#include<stdio.h>
#include<iostream>
#include<algorithm>
#include<cstring>
#define N 200005
using namespace std;
char buf[1<<20],*p1,*p2;
#define GC (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?0:*p1++)
inline int _R() {
	int d=0;char t;bool ty=1;
	while (t=GC,(t<'0'||t>'9')&&t!='-');
	t=='-'?(ty=0):(d=t-'0');
	while (t=GC,t>='0'&&t<='9')d=(d<<3)+(d<<1)+t-'0';
	return ty?d:-d;
}
inline void _S(char *c) {
	char *t=c,ch;
	while(ch=GC,ch==' '||ch=='\n'||ch=='\r');
	*t++=ch;
	while (ch=GC,ch!=' '&&ch!='\n'&&ch!='\r')*t++=ch;
	*t=0;
}
const int mod=1e9+7;
int n,m,col[N],All,blk,Pow[N];char s[N];
int TOT,LA[N],NE[N],EN[N],D[N];
int dfn[N],low[N],cut[N],si[N],be[N],f[N],g[N],mark[N],VT;
void Link(int x,int y)
{
	EN[++TOT]=y;NE[TOT]=LA[x];LA[x]=TOT;
	EN[++TOT]=x;NE[TOT]=LA[y];LA[y]=TOT;
}
void Tarjan(int x,int fa)
{
	dfn[x]=low[x]=++VT;
	si[blk]+=col[x];
	be[x]=blk;
	f[x]=g[x]=col[x];
	for(int i=LA[x];i;i=NE[i])
	{
		int y=EN[i];if(y==fa)continue;
		if(!dfn[y])
		{
			Tarjan(y,x);
			low[x]=min(low[x],low[y]);
			f[x]+=f[y];
			if(low[y]>=dfn[x])
			{
				mark[x]|=f[y]&1;
				cut[x]++;g[x]+=f[y];
			}
		}
		else low[x]=min(low[x],dfn[y]);
	}
	if(fa==0)cut[x]--;
}
void Init()
{
	VT=blk=TOT=0;
	fill(LA,LA+n+1,0);
	fill(D,D+n+1,0);
	fill(f,f+n+1,0);
	fill(g,g+n+1,0);
	fill(si,si+n+1,0);
	fill(dfn,dfn+n+1,0);
	fill(cut,cut+n+1,0);
	fill(mark,mark+n+1,0);
}
void Solve()
{
	int i,j,k,x,y,flag=0;Init();
	n=_R();m=_R();
	for(i=1;i<=m;i++)
	{
		x=_R();y=_R();
		Link(x,y);D[x]++;D[y]++;
	}
	_S(s+1);All=m-n;
	for(i=1;i<=n;i++)col[i]=s[i]-48;
	for(i=1;i<=n;i++)
	{
		if(dfn[i]!=0)continue;
		blk++;All++;Tarjan(i,0);flag+=si[blk]&1;
	}
	if(flag)printf("0 ");else printf("%d ",Pow[All]);
	for(i=1;i<=n;i++)
	{
		if(mark[i])printf("0 ");
		else if(flag-(si[be[i]]&1))printf("0 ");
		else if(si[be[i]]-g[i]&1)printf("0 ");
		else printf("%d ",Pow[All-D[i]+cut[i]+1]);
	}
	puts("");
}
int main()
{
    freopen("invert2.in", "r", stdin);
    freopen("invert2.ans", "wb", stdout);
	Pow[0]=1;for(int i=1;i<N;i++)Pow[i]=(Pow[i-1]<<1)%mod;
	int T;T=_R();
	while(T--)Solve();
}