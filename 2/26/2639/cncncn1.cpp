#include<cstdio>
#include<vector>
#include<cstring>
using namespace std;
struct data
{
	long long to,s;	
};
vector<data> v[200010];
bool gone[200010];
long long lenth[200010],sonmax[200010],deep[200010],lchy[200010],cn1[200010],fa[200010];
long long xmax,lmax,chy;
void dfs(long long x)
{
	for(long long i=0;i<v[x].size();i++)
	{
		long long to1=v[x][i].to;
		long long s1=v[x][i].s;
		if(gone[to1]==true)
		{
			continue;
		}
		fa[to1]=x;
		deep[to1]=deep[x]+1;
		gone[to1]=true;
		lenth[to1]=lenth[x]+s1;
		if(lmax<=lenth[to1])
		{
			lmax=lenth[to1];
			xmax=to1;
		}
		dfs(to1);
		sonmax[x]=max(sonmax[x],s1+sonmax[to1]);
	}
}
int main()
{
	
//	freopen("a.in","r",stdin);
	long long n;
	scanf("%lld",&n);
	for(long long i=0;i<n-1;i++)
	{
		long long a,b,c;
		scanf("%lld %lld %lld",&a,&b,&c);
		data cn;
		cn.to=a;
		cn.s=c;
		v[b].push_back(cn);
		cn.to=b;
		v[a].push_back(cn);
	}
	gone[1]=true;	
	dfs(1);
	memset(gone,0,sizeof(gone));
	memset(lenth,0,sizeof(lenth));
	memset(sonmax,0,sizeof(sonmax));
	memset(deep,0,sizeof(deep));
	memset(fa,0,sizeof(fa));


	gone[xmax]=true;
	dfs(xmax);
	
	
	
	
	
	
	
	long long ans=0;
	
	
	
	
	
	
	
	/*for(long long i=1;i<=n;i++)
	{
		if(lenth[i]==0||sonmax[i]==0)
		{
			lchy[deep[i]]=1;
			continue;
		}
		if(sonmax[i]+lenth[i]==lmax)
		{
			
			
			
			
			
			
			
			if(lchy[deep[i]]==1||cn1[deep[i]]==-1)
			{
				for(long long j=0;j<v[i].size();j++)
				{
					long long to1=v[i][j].to;
					long long s1=v[i][j].s;
					if(lenth[to1]-s1=lenth[i])
					{
						cn1[deep[to1]]=-1;
					}
				}
				cn1[deep[i]]=-1;
				continue;
			} 
			
			
			
			
			
			
			
			
			
			cn1[deep[i]]=1;
			lchy[deep[i]]=1;
		}
	}
	
	
	
	
	
	
	
	for(long long i=1;i<=n;i++)
	{
		if(cn1[i]==1)
		{
			ans++;
		}
	}
	
	*/
	
	
	//xmax
	
	
	long long latest=xmax;
	long long nst=0;
	
	long long x=xmax;
	
	while(1)
	{
		long long fath=fa[x];
		if(fath==0)
		{
			break;
		}
		long long asize=v[fath].size();
		
		
		
		for(long long i=0;i<asize;i++)
		{
			long long to1=v[fath][i].to;
			long long s1=v[fath][i].s;
			if(x==to1)
			{
				continue;
			}
			if(sonmax[to1]+s1==sonmax[fath])
			{
				latest=fath;
			}
		}
		
		
		for(long long i=0;i<asize;i++)
		{
			long long to1=v[fath][i].to;
			long long s1=v[fath][i].s;
			if(x==to1||fa[fath]==to1)
			{
				continue;
			}
			if(sonmax[to1]+s1==lenth[fath])
			{
				nst=fath;
			}
		}
		
		x=fath;
		
		
	}
	
	printf("%lld\n%lld",lmax,deep[latest]-deep[nst]);
	
	
	
	return 0;
}