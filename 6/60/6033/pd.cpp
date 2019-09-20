#include<stdio.h>
#include<algorithm>
#define ll long long
using namespace std;
int g[105][105];
ll f[2][105][105],las,pre;
int n,m,sx,sy,t;
int main()
{
	scanf("%d%d%d%d%d",&n,&m,&sx,&sy,&t);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)
			scanf("%d",&g[i][j]);
	for(int i=0;i<=n+1;i++)
		for(int j=0;j<=m+1;j++) f[0][i][j]=f[1][i][j]=-3e18;
	f[0][sx][sy]=0;
	for(int i=1;i<=min(t,10100);i++)
	{
		int p=((i-1)&1),nw=(i&1);
		for(int x=1;x<=n;x++)
		{
			int y;
			if((sx+sy)&1) y=(((x&1)^nw)?2:1);
			else y=(((x&1)^nw)?1:2);
			for(;y<=m;y+=2) f[nw][x][y]=max(f[p][x-1][y],max(f[p][x][y-1],max(f[p][x+1][y],f[p][x][y+1])))+g[x][y];
		}
		if(nw==0) swap(las,pre),las=f[0][sx][sy];
	}
	if(t<=10100) printf("%lld\n",f[0][sx][sy]);
	else printf("%lld",f[0][sx][sy]+1ll*(t-10100)/2*(las-pre));
	return 0;
}