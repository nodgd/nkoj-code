#include<iostream>
#include<algorithm>
#include<cstdio>
#include<cmath>
#include<cstring>
#include<cstdlib>
using namespace std;
#define INF 1000000000
int dp[13][102][4100],f[4100],DP[13][13][4100];
int head[13],num,v[200],Next[200],cost[200],q[20],n,m;
void add(int x,int y,int z){
	v[++num]=y;Next[num]=head[x];head[x]=num;cost[num]=z;
}
void solved(){
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)head[i]=0;num=1;
	while(m--){
		int x,y,z;
		scanf("%d%d%d",&x,&y,&z);
		add(x,y,z);
		add(y,x,z);
	}
	int z=1<<n;
	for(int i=0;i<z;i++)
		for(int j=1;j<=num;j++)
			for(int k=1;k<=n;k++)dp[k][j][i]=INF;
	for(int i=1;i<=n;i++)dp[i][1][1<<(i-1)]=0;
	for(int k=1;k<z;k++)
		for(int i=1;i<=n;i++)
			for(int j=1;j<=num;j++)
				if(dp[i][j][k]<INF){
					int u;
					if(j==1)u=i;
					else u=v[j];
					for(int t=head[u];t;t=Next[t])
						if(t!=(j^1) && (((k>>(v[t]-1))&1)==0 || v[t]==i))
						dp[i][t][k|(1<<(v[t]-1))]=min(dp[i][t][k|(1<<(v[t]-1))],dp[i][j][k]+cost[t]);
				}
	for(int i=0;i<z;i++)f[i]=INF;
	for(int i=1;i<=n;i++)
		for(int j=2;j<=num;j++)
			if(v[j]==i)
			for(int k=0;k<z;k++)f[k]=min(f[k],dp[i][j][k]);
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			for(int k=0;k<z;k++)DP[i][j][k]=INF;
	for(int i=1;i<=n;i++)
		for(int j=2;j<=num;j++)
			for(int k=0;k<z;k++)DP[i][v[j]][k]=min(DP[i][v[j]][k],dp[i][j][k]);
	for(int i=1;i<z;i++)
		for(int j=(i-1)&i;j;j=(j-1)&i){
			q[0]=0;
			for(int k=1;k<=n;k++)
				if((j>>(k-1))&1)q[++q[0]]=k;
			for(int k1=1;k1<=q[0];k1++)
				for(int k2=k1;k2<=q[0];k2++)
					f[i]=min(f[i],f[j]+DP[q[k1]][q[k2]][(i^j)|(1<<(q[k1]-1))|(1<<(q[k2]-1))]);
		}
	if(f[z-1]<INF)cout<<f[z-1]<<endl;
		else printf("Impossible\n");
}
int main(){
	int T;
	scanf("%d",&T);
	while(T--)solved();
	return 0;
}