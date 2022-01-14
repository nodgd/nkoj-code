#include<bits/stdc++.h>
#define re //register
using namespace std;
inline int read(){
	re int t=0;re char v=getchar();
	while(v<'0')v=getchar();
	while(v>='0')t=(t<<3)+(t<<1)+v-48,v=getchar();
	return t;
}
int n,a[500002],f[500002],head[500002],cnt,w[500002],g[500002],du[500002],pre[500002],suf[500002];
struct edge{
	int to,next;
}e[1000002];
struct node{
	int x,y;
	bool operator <(const node A)const{return y>A.y;}
};
vector<node>F[500002];
inline void add(re int x,re int y){e[++cnt]=(edge){y,head[x]},head[x]=cnt,++du[x],++du[y];}
inline void dfs(re int x,re int y){
	for(re int i=head[x];i;i=e[i].next)
		if(e[i].to^y){
			dfs(e[i].to,x),F[x].push_back((node){e[i].to,f[e[i].to]});
		}
	sort(F[x].begin(),F[x].end());
	for(re int j=0;j<F[x].size();++j)f[x]=max(f[x],F[x][j].y+(j/w[x])+1);
}
inline void dfs1(re int x,re int y){
	if(x^1)F[x].push_back((node){y,g[x]});
	sort(F[x].begin(),F[x].end());
	for(re int i=0;i<F[x].size();++i){
		pre[i]=F[x][i].y+(i/w[x])+1;
		if(i)pre[i]=max(pre[i],pre[i-1]);
	}
	if(F[x].size())f[x]=pre[F[x].size()-1];
	suf[F[x].size()]=0;
	for(re int i=F[x].size()-1;~i;--i){
		suf[i]=F[x][i].y+((i-1)/w[x])+1;
		if(i)suf[i]=max(suf[i],suf[i+1]);
	}
	for(re int i=0;i<F[x].size();++i)g[F[x][i].x]=max(i?pre[i-1]:0,suf[i+1]);
	for(re int i=head[x];i;i=e[i].next)
		if(e[i].to^y)
			dfs1(e[i].to,x);
}
int main(){
	n=read();
	for(re int i=1;i<=n;++i)w[i]=read();
	for(re int i=1,x,y;i<n;++i)x=read(),y=read(),add(x,y),add(y,x);
	dfs(1,1),dfs1(1,1);
	for(re int i=1;i<=n;++i)printf("%d\n",f[i]);
}
