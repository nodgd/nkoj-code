#include<cstdio>
#include<queue>
#include<cstring>
#include<algorithm>
using namespace std;
const int N=200010;
typedef long long ll;
ll cnt=0,head[N],n,d[N],maxn,pos,pos1,max_distance[N];
ll nodgd,father[N],start,end_,dep[N];
bool vis[N],flag=1;
struct node{
	ll next,to,dis;
};node p[N<<1];
void addedge(ll x,ll y,ll z)
{
	cnt++; p[cnt].next=head[x]; p[cnt].to=y; p[cnt].dis=z; head[x]=cnt;
}
void bfs(int s)
{
	queue<int> q;
	q.push(s);
	while(!q.empty())
	{
		int x=q.front(); q.pop(); vis[x]=1;
		for(int i=head[x];i;i=p[i].next)
		{
			int y=p[i].to;
			if(vis[y]) continue;
			
			d[y]=d[x]+p[i].dis;
			if(d[y]>maxn) {maxn=d[y]; pos=y;}
			q.push(y);
		}
	}
}
ll dfs(int x,int fa)
{
	nodgd=0; father[x]=fa; dep[x]=dep[fa]+1;
	for(int i=head[x];i;i=p[i].next)
	{
		ll y=p[i].to;
		if(y==fa) continue;
		d[y]=d[x]+p[i].dis;
		if(d[y]>maxn)  {maxn=d[y]; pos1=y;}
		
		max_distance[y]=dfs(y,x);
		
		nodgd=max(nodgd,max_distance[y]+p[i].dis);
	}
	return nodgd;
}
void get_start(int x,int son)
{
	if(x==0) return;
	for(int i=head[x];i;i=p[i].next)
	{
		int y=p[i].to;
		if( y==son || y==father[x] ) continue;
		
	    if( d[x] == max_distance[y] + p[i].dis  ) start=x; 	
	    
		if( max_distance[y]+p[i].dis == d[pos1]-d[x] )  end_=x;
		
		if(dep[start]>=dep[end_]) {printf("%lld\n0",maxn); flag=0; return;}
 	}
	get_start( father[x] , x ); return;
}
int main()
{
	scanf("%d",&n); int a,b,c;
	memset(d,0,sizeof(d));
	memset(vis,0,sizeof(vis));
	memset(dep,0,sizeof(dep));
	for(ll i=1;i<n;i++)
	{
		scanf("%d%d%d",&a,&b,&c);
		addedge(a,b,c);
		addedge(b,a,c);
	}
	maxn=0;
	bfs(1);
	memset(d,0,sizeof(d)); maxn=0;
	memset(dep,0,sizeof(dep));
	memset(max_distance,0,sizeof(max_distance)); 
	memset(father,0,sizeof(father));
	dfs(pos,0);   // OK
	start=pos; end_=pos1;  //start 表示从上面下来的;  end 表示从下面上去的
	
	get_start(father[end_],end_);
	
	if(flag)  printf("%lld\n%lld",maxn, dep[end_]-dep[start] );
	return 0;
}