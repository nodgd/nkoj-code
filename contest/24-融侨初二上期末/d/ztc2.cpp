#include<stdio.h>
#include<time.h>
int n,Last[500002],Next[1000002],End[1000002];
long long val[1000002],ans=0,id[500002],t[500002],d[500002];
void dfs(int p,int f){
	for(int i=Last[p];i;i=Next[i])if(End[i]!=f){
		t[End[i]]=t[p]+val[i];
		dfs(End[i],p);
		ans+=val[i]*2;
		t[id[End[i]]]-=val[i]*2;
		if(!id[p]||t[id[p]]>t[id[End[i]]])id[p]=id[End[i]];
	}Next[Last[p]]?(t[p]=0):(id[p]=p);
}
int main(){
	scanf("%d",&n);
	for(int i=1;i<n+n-2;i+=2){
		scanf("%d%d%lld",&End[i+1],&End[i],&val[i]);val[i+1]=val[i];
		Next[i]=Last[End[i+1]];Last[End[i+1]]=i;
		Next[i+1]=Last[End[i]];Last[End[i]]=i+1;
	}dfs(1,0);
	for(int i=1;i<=n;i++)ans+=(t[i]<0)*t[i];
	printf("%lld\n",ans);
	fprintf(stderr, "clock=%d\n", clock());
}
