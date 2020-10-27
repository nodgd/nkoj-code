#include<cstdio>
#include<iostream>
#include<cmath>
#include<cstring>
#include<queue>
using namespace std;
void fuck_off()
{
	printf("0");
	exit(0);
}
const int maxn=1010;
typedef long long ll;
typedef double dd;
const dd lim=1208925819614629174706176.000000;
struct edge{
    int next,to;
}g[maxn];
int head[maxn],cnt;
void add(int from,int to)
{
    g[++cnt].next=head[from];
    g[cnt].to=to;
    head[from]=cnt;
}
int n,m;
ll f[maxn];
dd f1[maxn];
bool mark[maxn][maxn];
bool markd[maxn][maxn];
ll dfsgs(int x,int t)
{
	if(mark[t][x])return 0;
	mark[t][x]=1;
    ll res=0;
    for(int i=head[x];i;i=g[i].next)
    {int v=g[i].to;res+=dfsgs(v,t);}
    return f[x]+res;
}
dd dfsgsd(int x,int t)
{
	if(markd[t][x])return 0;
	markd[t][x]=1;
    dd res=0.0;
    for(int i=head[x];i;i=g[i].next)
    {int v=g[i].to;res+=dfsgsd(v,t);}
    return f1[x]+res;
}
void dfs(int x)
{
	if(f[x])return;
    for(int i=head[x];i;i=g[i].next)
    {
        int v=g[i].to;
        dfs(v);
    }
    ll res=0;
    dd resd=0.0;
    for(int i=head[x];i;i=g[i].next)
    {
        int v=g[i].to;
        res+=-dfsgs(v,x);
        resd+=-dfsgsd(v,x);
    }
    f[x]+=res;
    f1[x]+=res;
    if(abs(f1[x])-lim>0.000001){
    	fuck_off();
	}
}
int in[maxn];
bool ph()
{
	queue<int>q;
	for(int i=1;i<=n;i++)if(!in[i])q.push(i);
	int cnt=0;
	while(!q.empty()){
		int x=q.front();
		q.pop();
		cnt+=1;
		for(int i=head[x];i;i=g[i].next)
		{
			int v=g[i].to;
			in[v]--;
			if(!in[v])q.push(v);
		}
	}
	if(cnt!=n)return 1;
	return 0;
}
ll k=0;

int main()
{
    freopen("input.txt","r",stdin);
    scanf("%lld",&k);
    fclose(stdin);
    freopen("output.txt","r",stdin);
    scanf("%d%d",&n,&m);
    if(n>1000||m>1000){
    	fuck_off();
	}
    int i,j;
    for(i=1;i<=m;i++)
    {
        int a,b;
        scanf("%d%d",&a,&b);
        if(a>n||b>n)
        {
        	fuck_off();
		}
		add(b,a);
        in[a]++;
    }
    int fuck;
    if (scanf("%d",&fuck)!=-1) {
    	fuck_off();
	}
    if(ph()){
    	fuck_off();
	}
    f[1]=1;
    dfs(n);
    dd k1=1.0*k;
    if(f[n]==k&&abs(f1[n]-k1)<1000000000.0){
    	printf("1");
    	return 0;
	}
    fuck_off();
    fclose(stdin);
    return 0;
}
