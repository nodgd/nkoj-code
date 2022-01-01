#include<bits/stdc++.h>
using namespace std;
#define ll long long
char buf[1<<20],*p1,*p2;
#define GC (p1==p2&&(p2=(p1=buf)+fread(buf,1,1<<20,stdin),p1==p2)?0:*p1++)
template<class T> inline void read(T &n){
	char ch=GC;T w=1,x=0;
	while(!isdigit(ch)){if(ch=='-') w=-1;ch=GC;}
	while(isdigit(ch)){x=(x<<3)+(x<<1)+(ch^48);ch=GC;}
	n=x*w;
}
const int maxn=155;
const int maxm=605;
const int inf=0x3f3f3f3f;
int n,m,fa[maxn],R[maxn],B[maxn],ER[maxn],EB[maxn];
int last[maxn],Next[maxm<<1],to[maxm<<1],w[maxm<<1],dis[maxm<<1],cnt=1;
inline void addedge(int x,int y,int z,int d){
	Next[++cnt]=last[x],last[x]=cnt;
	to[cnt]=y,w[cnt]=z,dis[cnt]=d;
}
inline void add(int x,int y,int z,int d){
	addedge(x,y,z,d),addedge(y,x,0,-d);
}
int st,ed,Dis[maxn],vis[maxn],pre[maxn],flow[maxn];
queue <int> Q;
bool spfa(){
    memset(Dis,0x3f,sizeof(Dis));
    Q.push(st),vis[st]=1;
    Dis[st]=pre[ed]=0;
    flow[st]=inf;
    while(!Q.empty()){
        int u=Q.front();Q.pop();
        vis[u]=0;
        for(int i=last[u];i;i=Next[i]){
            int v=to[i];
            if(w[i]&&Dis[v]>Dis[u]+dis[i]){
                Dis[v]=Dis[u]+dis[i];
                flow[v]=min(flow[u],w[i]);
                if(!vis[v]) Q.push(v),vis[v]=1;
                pre[v]=i;
            }
        }
    }
    return pre[ed];
}
int EK(){
    int res=0;
    while(spfa()){
        res+=Dis[ed]*flow[ed];
        for(int i=ed;i!=st;i=to[pre[i]^1]){
            w[pre[i]]-=flow[ed];
            w[pre[i]^1]+=flow[ed];
        }
    }
    return res;
}
int sumR[maxn],sumB[maxn],sum[maxn];
vector <int> son[maxn];
void dfs1(int x){
	for(auto v:son[x]){
		sumR[v]=sumR[x]+ER[v];
		sumB[v]=sumB[x]+EB[v];
		dfs1(v);
	}
}
void dfs2(int x){
	int tmp=0;
	for(auto v:son[x]){
		dfs2(v);
		int L=max(sum[v]-R[v],0);
		int R=min(sum[v],B[v]);
		add(v,x,R-L,0);
		sum[x]+=sum[v];
		tmp-=R;
	}
	tmp+=min(sum[x],B[x]);
	if(tmp>0) add(st,x,tmp,0);
	if(tmp<0) add(x,ed,-tmp,0);
}
int main(){
    // freopen("path.in", "r", stdin);
    // freopen("path.out", "w", stdout);
	read(n),read(m),ed=n+1;
	for(int i=2;i<=n;i++){
		read(fa[i]),son[fa[i]].push_back(i);
		read(R[i]),read(B[i]),read(ER[i]),read(EB[i]);
	}
	dfs1(1);
	for(int i=2;i<=n;i++) EB[i]-=ER[i];
	int ans=0;
	for(int i=1,x,y,vr,vb;i<=m;i++){
		read(x),read(y),read(vr),read(vb);
		sum[y]++,sum[x]--;
		vr+=sumR[y]-sumR[x];
		vb+=sumB[y]-sumB[x];
		ans+=vr,add(y,x,1,vb-vr);
	}
	dfs2(1);
	ans+=EK();
	for(int i=last[st];i;i=Next[i])
		if(w[i]) puts("-1"),exit(0);
	for(int i=last[ed];i;i=Next[i])
		if(w[i^1]) puts("-1"),exit(0);
	cout<<ans<<endl;
	return 0;
}