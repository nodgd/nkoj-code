#include<stdio.h>
#include<bits/stdc++.h>
#pragma GCC optimize("Ofast")
#pragma GCC optimize(2)
#pragma GCC optimize(3)
#pragma GCC optimize("inline")
#pragma GCC optimize("-fgcse")
#pragma GCC optimize("-fgcse-lm")
#define H 1000005
#define inf 123456789
using namespace std;
int LA[H],ED[H],NT[H],tot,N,M,cnt,f1[H],f2[H],MK[H];
#ifdef ONLINE_JUDGE
char buf[1<<20],*p1,*p2;
#define GC (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?0:*p1++)
#else
#define GC getchar()
#endif
inline int R()
{
	char t=GC;
	int x=0;
	while(!isdigit(t)) t=GC;
	while(isdigit(t)) x=(x<<1)+(x<<3)+t-48,t=GC;
	return x;
}
inline void LB(int &u,int &v){
	ED[++tot]=v;NT[tot]=LA[u];LA[u]=tot;
	ED[++tot]=u;NT[tot]=LA[v];LA[v]=tot;
}
inline void DFS(int u,int fa,int far){
	f1[u]=-inf;f2[u]=inf;
	for(int i=LA[u];i;i=NT[i]){
		int v=ED[i];
		if(v!=fa){
			DFS(v,u,far);
			f1[u]=f1[v]+1>f1[u]?f1[v]+1:f1[u];
			f2[u]=f2[v]+1<f2[u]?f2[v]+1:f2[u];
		}
	}	
	if(MK[u]&&f2[u]>far)f1[u]=max(0,f1[u]);
	if(f2[u]+f1[u]<=far)f1[u]=-inf;
	if(f1[u]==far){cnt++;f2[u]=0;f1[u]=-inf;}
}
inline bool check(int Mid){
	cnt=0;
	DFS(1,0,Mid);
	if(f1[1]>=0)cnt++;
	return cnt<=M;
}
int main(){
	N=R();M=R();
	for(int i=1;i<=N;i++){
		int a;a=R();
		MK[i]=a;
	}
	for(int i=1;i<N;i++){
		int u,v;u=R();v=R();
		LB(u,v);
	}
	int l=0,r=N/2,ans=N;
	while (l<=r)
    {
        int mid=(l+r)>>1; 
        if (check(mid))ans=mid,r=mid-1;
        else l=mid+1;
    }
	printf("%d",ans);
}