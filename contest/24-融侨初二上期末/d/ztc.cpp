#include<stdio.h>
#include<vector>
#include<algorithm>
std::vector<long long> V[500002],e;
int n,Last[500002],Next[1000002],End[1000002];
long long val[1000002],ans=0;
void dfs(int p,int f){
	for(int i=Last[p];i;i=Next[i])if(End[i]!=f){
		dfs(End[i],p);
		ans+=val[i]*2;
		V[End[i]][0]-=val[i]*2;
		for(auto j:V[End[i]])V[p].push_back(j+val[i]);
		V[End[i]].clear();
		e.swap(V[End[i]]);
	}
	if(V[p].empty())V[p].push_back(0);
	std::sort(V[p].begin(),V[p].end());
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<n+n-2;i+=2){
		scanf("%d%d%d",&End[i+1],&End[i],&val[i]);val[i+1]=val[i];
		Next[i]=Last[End[i+1]];Last[End[i+1]]=i;
		Next[i+1]=Last[End[i]];Last[End[i]]=i+1;
	}dfs(1,0);for(auto i:V[1])ans+=(i<0)*i;
	printf("%lld\n",ans);
}
