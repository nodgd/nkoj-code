#include<bits/stdc++.h>
#define ll long long
using namespace std;
ll val[500005],f[500005],sum[500005],sum1[500005],premax[500005],sufmax[500005];
int N,M,Belong[500005],U[500005],V[500005];
vector <int> road[500005];
int Q[500005],Tail;
vector <int> Each[500005];
int In[500005],sz[500005],Deg[500005],dfn[500005],tot,Dcc,low[500005];
queue <int> q;
void dfs(int u){
	dfn[u]=low[u]=++tot;
	In[u]=1;Q[++Tail]=u;
	for(int v:road[u]){
		if(!dfn[v]){
			dfs(v);
			low[u]=min(low[u],low[v]);
		}else if(In[v])low[u]=min(low[u],dfn[v]);
	}
	if(low[u]==dfn[u]){
		++Dcc;ll Sum=0;
		while(Q[Tail]!=u){
			int Id=Q[Tail];--Tail;
			In[Id]=0;Sum+=val[Id];sum1[Id]=Sum;++sz[Dcc];
			Each[Dcc].push_back(Id);
			sum[Dcc]+=val[Id];
			Belong[Id]=Dcc;
		}
		Sum+=val[u];
		Belong[u]=Dcc;sum[Dcc]+=val[u];--Tail;In[u]=0;++sz[Dcc];
		sum1[u]=Sum;Each[Dcc].push_back(u);
	}
	return ;
}
int main(){
	// freopen("route.in","r",stdin);
	// freopen("route.out","w",stdout);
    scanf("%d%d",&N,&M);
    for(int i=1;i<=N;++i)scanf("%lld",&val[i]);
    for(int i=1;i<=M;++i){
    	scanf("%d%d",&U[i],&V[i]);
    	road[U[i]].push_back(V[i]);
	}
	for(int i=1;i<=N;++i)if(!dfn[i])dfs(i);
	for(int i=1;i<=M;++i)if(Belong[U[i]]!=Belong[V[i]])Deg[Belong[V[i]]]++;
	for(int i=1;i<=Dcc;++i)if(Deg[i]==0)q.push(i);
	while(!q.empty()){
		int dog=q.front();q.pop();
		premax[0]=sufmax[sz[dog]+1]=0;
		for(int i=1;i<=sz[dog];++i)premax[i]=max(premax[i-1],f[Each[dog][i-1]]+sum[dog]+sum1[Each[dog][i-1]]);
		for(int i=sz[dog];i>=1;--i)sufmax[i]=max(sufmax[i+1],f[Each[dog][i-1]]+sum1[Each[dog][i-1]]);
		for(int i=1;i<=sz[dog];++i){
			int Point=Each[dog][i-1];
			ll Val=max(premax[i-1]+val[Point]-sum1[Point],sufmax[i]+val[Point]-sum1[Point]);
			Val=max(Val,sum[dog]);
			for(int v:road[Point]){
				if(Belong[v]!=dog){
					f[v]=max(f[v],Val);
					Deg[Belong[v]]--;
					if(Deg[Belong[v]]==0)q.push(Belong[v]);
				}
			}
		}
	}
	ll res=0LL;
	for(int i=1;i<=N;++i)res=max(res,f[i]+sum[Belong[i]]);
	cout<<res;
	return 0;
}
