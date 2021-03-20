#include<stdio.h>
#include<algorithm>
#include<string.h>
#include<vector>
#define N 100005
#define RG register
using namespace std;
char buf[1<<20],*p1,*p2;
#define GC (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?0:*p1++)
inline void _R(int &x)
{
	char t=GC;
	while(t<48||t>57)t=GC;
	for(x=0;t>47&&t<58;t=GC)x=(x<<3)+(x<<1)+t-48;
}
const int mod=1e9+7;
inline int add(int a,int b){a+=b;return a>=mod?a-mod:a;}
inline int sub(int a,int b){a-=b;return a<0?a+mod:a;}
inline int mul(int a,int b){return 1ll*a*b%mod;}
inline int ksm(int a,int b){int o;for(o=1;b;b>>=1,a=mul(a,a))if(b&1)o=mul(o,a);return o;}
inline void inc(int &a,int b){a=add(a,b);}
inline void dec(int &a,int b){a=sub(a,b);}
int n,m,w[N];
vector<int>B[N];
int TOT,LA[N],NE[N<<1],EN[N<<1];
int VT,dfn[N],dep[N],All,f[N],g[N],fa[N][18];
struct data
{
	int u,d,s;
	void init(){u=d=0;s=1;}
	void init(int x){u=d=s=x;}
}A[N][18];
data operator+(const data &a,const data &b)
{
	return (data){add(a.u,mul(b.u,a.s)),
				  add(b.d,mul(b.s,a.d)),
				  mul(a.s,b.s)};
}
void Link(int x,int y)
{
	EN[++TOT]=y;NE[TOT]=LA[x];LA[x]=TOT;
	EN[++TOT]=x;NE[TOT]=LA[y];LA[y]=TOT;
}
void DFS1(int x,int pa)
{
	f[x]=1;dfn[x]=++VT;
	dep[x]=dep[pa]+1;
	for(int i=LA[x];i;i=NE[i])
	{
		int y=EN[i];if(y==pa)continue;
		DFS1(y,x);f[x]=mul(f[x],f[y]+1);
	}
	inc(All,f[x]);
	g[x]=ksm(f[x]+1,mod-2);
}
void DFS2(int x,int pa)
{
	RG int i,y;
	for(i=1,y=fa[x][0];fa[y][i-1];y=fa[x][i],++i)
	{
		fa[x][i]=fa[y][i-1];
		A[x][i]=A[x][i-1]+A[y][i-1];
	}
	for(i=LA[x];i;i=NE[i])
	{
		y=EN[i];if(y==pa)continue;
		A[y][0].init(mul(f[x],g[y]));
		fa[y][0]=x;DFS2(y,x);
	}
}
int LCA(int x,int y)
{
	if(dep[x]<dep[y])swap(x,y);
	int i,t=dep[x]-dep[y];
	for(i=0;i<=17;i++)
	if(t>>i&1)x=fa[x][i];
	if(x==y)return x;
	for(i=17;i>=0;i--)
	if(fa[x][i]!=fa[y][i])x=fa[x][i],y=fa[y][i];
	return fa[x][0];
}
int a,b,c,na,nb,nc,ans,sia[N],sib[N],sic[N],dp[60][6][6][6];
int V,P[60];vector<int>G[N];
int top,s[60],tl,Q[60],id[N];
bool cmp(int a,int b){return dfn[a]<dfn[b];}
void Build()
{
	RG int i,t;top=tl=0;
	sort(P+1,P+V+1,cmp);
	if(P[1]!=1)s[++top]=1,Q[++tl]=1;
	for(i=1;i<=V;i++)
	{
		t=0;
		while(top)
		{
			t=LCA(P[i],s[top]);
			if(top>1&&dep[t]<dep[s[top-1]])G[s[top-1]].push_back(s[top]),top--;
			else if(dep[t]<dep[s[top]]){G[t].push_back(s[top]),top--;break;}
			else break;
		}
		if(s[top]!=t)s[++top]=t,Q[++tl]=t;
		s[++top]=P[i];Q[++tl]=P[i];
	}
	for(t=s[top--];top;t=s[top--])G[s[top]].push_back(t);
	for(i=1;i<=tl;i++)id[Q[i]]=i;
}
void DP(int x,int pa)
{
	RG int i,j,k,r,t,y,p,tmp,ex=f[x],xx=id[x],uu;data up;
	for(auto u:G[x])DP(u,x);
	memset(dp[xx],0,sizeof(dp[xx]));
	sia[x]=w[x]==a;
	sib[x]=w[x]==b;
	sic[x]=w[x]==c;
	dp[xx][sia[x]][sib[x]][sic[x]]=1;
	for(auto u:G[x])
	{
		up.init();p=u;uu=id[u];
		for(i=17;i>=0;i--)
		if(dep[fa[p][i]]>dep[x])up=up+A[p][i],p=fa[p][i];
		for(i=sia[x];i>=0;i--)
		for(j=sib[x];j>=0;j--)
		for(k=sic[x];k>=0;k--)
		{
			if(dp[xx][i][j][k]==0)continue;
			for(r=sia[u];r>=0;r--)
			for(t=sib[u];t>=0;t--)
			for(y=sic[u];y>=0;y--)
			{
				tmp=mul(dp[uu][r][t][y],up.s);
				if(r+t+y==0)inc(tmp,up.d);
				inc(dp[xx][i+r][j+t][k+y],mul(tmp,dp[xx][i][j][k]));
			}
		}
		inc(sia[x],sia[u]);
		inc(sib[x],sib[u]);
		inc(sic[x],sic[u]);
		ex=mul(ex,g[p]);
	}
	for(i=sia[x];i>=0;i--)
	for(j=sib[x];j>=0;j--)
	for(k=sic[x];k>=0;k--)dp[xx][i][j][k]=mul(dp[xx][i][j][k],ex);
	up.init();
	for(p=x,i=17;i>=0;i--)
	if(dep[fa[p][i]]>dep[pa])up=up+A[p][i],p=fa[p][i];
	if(na+nb+nc==0)
	{
		tmp=0;
		for(i=0;i<=sia[x];i++)
		for(j=0;j<=sib[x];j++)
		for(k=0;k<=sic[x];k++)if(i||j||k)inc(tmp,dp[xx][i][j][k]);
		dec(ans,mul(up.u+1,tmp));
	}
	else inc(ans,mul(up.u+1,dp[xx][na][nb][nc]));
	G[x].clear();
}
void Solve()
{
	V=0;
	_R(a);_R(na);_R(b);_R(nb);_R(c);_R(nc);
	for(auto e:B[a])P[++V]=e;
	for(auto e:B[b])P[++V]=e;
	for(auto e:B[c])P[++V]=e;
	ans=(na+nb+nc==0)?All:0;
	Build();DP(1,0);
	printf("%d\n",ans);
}
int main(int argc, char* argv[])
{
	freopen(argv[1], "r", stdin);
	freopen(argv[2], "wb", stdout);
	RG int i,j,k,x,y;
	_R(n);_R(m);
	for(i=1;i<=n;i++)_R(w[i]),B[w[i]].push_back(i);
	for(i=1;i<n;i++)
	{
		_R(x);_R(y);
		Link(x,y);
	}
	DFS1(1,0);DFS2(1,0);
	for(i=1;i<=m;i++)Solve();
}