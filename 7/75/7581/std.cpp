#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<ctime>
using namespace std;
const int inf=0x3f3f3f3f;
#define N 2020
inline int read(){
    int x=0,f=1;
    char c=getchar();
    while(c<'0'||c>'9'){
        if(c=='-')f=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        x=(x<<3)+(x<<1)+c-'0';
        c=getchar();
    }
    return x*f;
}
int n,a[N],dp[N],ans,dis[N],siz[N],son[N];
char s[N];
vector<int> G[N]; 
void dfs(int u,int fa){
	siz[u]=a[u];
	dis[u]=0;
	int maxson=-1;
	son[u]=0;
	for(auto v:G[u]){
		if(v==fa)continue;
		dfs(v,u);
		dis[v]+=siz[v];
		dis[u]+=dis[v];
		siz[u]+=siz[v];
		if(dis[v]>maxson){
			maxson=dis[v],son[u]=v;
		}
	}
	if(!son[u])return (void)(dp[u]=0);
	if(dis[u]>=(maxson<<1))dp[u]=dis[u]>>1;
	else dp[u]=dis[u]-maxson+min(dp[son[u]],((maxson<<1)-dis[u])/2);
}
int main(){
	// freopen("gather.in", "r", stdin);
	// freopen("gather.out", "w", stdout);
	n=read();
	scanf("%s",s+1);
	for(int i=1;i<=n;++i){
		a[i]=s[i]-'0';
	}
	for(int i=1;i<n;++i){
		int u=read(),v=read();
		G[u].push_back(v);
		G[v].push_back(u);
	}
	ans=inf;
	for(int i=1;i<=n;++i){
		dfs(i,0);
		if(dis[i]&1)continue;
		if(dp[i]*2>=dis[i]){
			ans=min(ans,dis[i]>>1);
		}
	}
	ans=ans==inf?-1:ans;
	printf("%d\n",ans);
	fprintf(stderr, "%d  clock=%d\n", ans, clock());
	return 0;
}

