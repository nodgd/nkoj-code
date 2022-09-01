#include <iostream>
#include <vector>
static char buf[1000000],*p1=buf,*p2=buf,obuf[1000000],*p3=obuf;
#define getchar() p1==p2&&(p2=(p1=buf)+fread(buf,1,1000000,stdin),p1==p2)?EOF:*p1++
#define putchar(x) (p3-obuf<1000000)?(*p3++=x):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x)
template<typename item>
inline void read(register item &x)
{
	bool flag=false;
    x=0;register char c=getchar();
    while(c<'0'||c>'9')
	{
		if(c=='-')
		flag=true;
		c=getchar();
	}
    while(c>='0'&&c<='9')x=(x<<3)+(x<<1)+(c^48),c=getchar();
    if(flag)
    x=-x;
}
static char cc[10000];
template<typename item>
inline void print(register item x)
{ 
	
	if(x==0)
	{
		cc[0]='0';
		putchar(cc[0]);
		return;
	}
	if(x<0)
	{
		cc[0]='-';
		putchar(cc[0]);
		x=-x;
	}
	register long long len=0;
	while(x)cc[len++]=x%10+'0',x/=10;
	while(len--)putchar(cc[len]);
}
int max(int a,int b)
{
	return a>b?a:b;
}
const int MAXN=5e5+50;

int N;
int Deg[MAXN],father[MAXN];
int	depth[MAXN],Maxdepth1[MAXN],Maxdepth2[MAXN],Max3[MAXN],MaxId[MAXN];//1是子树最深，2是子树第二深，3是子树外最远 
int ans1[MAXN],ans2[MAXN];//1是奇数，2是偶数 
int Sum[MAXN],MaxSum[MAXN];
struct Edge
{
	int x,y,Next;
}e[MAXN<<1];
int elast[MAXN],tot;
void Add(int x,int y)
{
	tot++;
	e[tot].x=x;
	e[tot].y=y;
	e[tot].Next=elast[x];
	elast[x]=tot;
}
struct Dot
{
	int Id,Cnt;
	Dot(){}
	Dot(int _Id,int _Cnt)
	{
		Id=_Id;
		Cnt=_Cnt;
	}
};
std::vector<Dot>Vec[MAXN];
void dfs1(int u,int fa)
{
	Maxdepth1[u]=Maxdepth2[u]=depth[u]=depth[fa]+1;
	MaxId[u]=u;
	father[u]=fa;
	for(int i=elast[u];i;i=e[i].Next)
	{
		int v=e[i].y;
		if(v==fa)
		continue;
		dfs1(v,u);
		if(Maxdepth1[v]>=Maxdepth1[u])
		{
			Maxdepth2[u]=Maxdepth1[u];
			Maxdepth1[u]=Maxdepth1[v];
			MaxId[u]=MaxId[v];
		}
		else
		{
			if(Maxdepth1[v]>Maxdepth2[u])
			{
				Maxdepth2[u]=Maxdepth1[v];
			}
		}
	}
}
void dfs2(int u,int fa)
{
	if(Max3[u])
	{
		Vec[Max3[u]].push_back(Dot(u,1));
	}
	for(int i=elast[u];i;i=e[i].Next)
	{
		int v=e[i].y;
		if(v==fa)
		continue;
		int Now=Maxdepth1[v]+1;
		if(Vec[Now].size()!=0&&Vec[Now].back().Id==u)
		{
			Vec[Now].back().Cnt++;
		}
		else
		{
			Vec[Now].push_back(Dot(u,1));
		}
	}
	for(int i=elast[u];i;i=e[i].Next)
	{
		int v=e[i].y;
		if(v==fa)
		continue;
		Max3[v]=Max3[u]+1;
		if(MaxId[v]==MaxId[u])
		{
			Max3[v]=max(Max3[v],Maxdepth2[u]+1);
		}
		else
		{
			Max3[v]=max(Max3[v],Maxdepth1[u]+1);
		}
		dfs2(v,u);
	}
}
int main()
{
	read(N);
//	scanf("%d",&N);
	for(int i=1;i<N;i++)
	{
		int x,y;
		read(x);
		read(y);
	//	scanf("%d%d",&x,&y);
		Add(x,y);
		Add(y,x);
		Deg[x]++;
		Deg[y]++;
	}
	
	dfs1(1,0);
	for(int i=1;i<=N;i++)
	{
		Maxdepth1[i]-=depth[i];
		Maxdepth2[i]-=depth[i];
	}
	dfs2(1,0);
	for(int i=1;i<=N;i++)
	{
		MaxSum[i]=-1e9;
	}
	for(int i=N;i>=1;i--) 
	{
		for(int j=0;j<Vec[i].size();j++) 
		{
			int u=Vec[i][j].Id,Cnt=Vec[i][j].Cnt;
			ans1[i]=max(ans1[i],Sum[u]+1);
			Sum[u]+=Cnt;
			MaxSum[father[u]]=max(MaxSum[father[u]],Sum[u]);
			ans1[i-1]=max(ans1[i-1],Sum[u]);
			ans2[i]=max(ans2[i],Sum[u]+max(0,max(MaxSum[u],Sum[father[u]])-2));
		}
	}
	for(int i=1;i<=N;i++)
	{
		ans1[0]=max(ans1[0],Deg[i]+1);
	}
	ans1[N+1]=ans2[N+1]=1;
	for(int i=N;i>=1;i--)
	{
		ans1[i]=max(ans1[i],ans1[i+1]);
		ans2[i]=max(ans2[i],ans2[i+1]);
	}
	for(int i=1;i<=N;i++)
	{
		if(i&1)
		{
			print(ans1[i>>1]);
		//	printf("%d ",ans1[i>>1]);
		}
		else
		{
			print(ans2[i>>1]);
		//	printf("%d ",ans2[i>>1]);
		}
		putchar(' ');
	}
	fwrite(obuf,p3-obuf,1,stdout);
}