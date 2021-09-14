#include<cstdio>
#include<cctype>
#include<vector>
#include<algorithm>
#include<ctime>
#define LL long long
#define maxn 100005
#define maxm 250005
using namespace std;
char cb[1<<15],*cs,*ct;
#define getc() (cs==ct&&(ct=(cs=cb)+fread(cb,1,1<<15,stdin),cs==ct)?0:*cs++)
inline void read(int &a){
	char c;while(!isdigit(c=getc()));
	for(a=c-'0';isdigit(c=getc());a=a*10+c-'0');
}
const int mod = 998244353;
int n,m,t,w,F[maxn];
int find(int x){return x==F[x]?x:F[x]=find(F[x]);}
namespace Tree{
	int fa[maxn],top[maxn],siz[maxn],son[maxn],dfn[maxn],tim,dep[maxn];
	int fir[maxn],nxt[maxn<<1],to[maxn<<1],tot;
	inline void line(int x,int y){nxt[++tot]=fir[x],fir[x]=tot,to[tot]=y;}
	void dfs1(int u){
		siz[u]=1;
		for(int i=fir[u],v;i;i=nxt[i]) if((v=to[i])!=fa[u]){
			fa[v]=u,dep[v]=dep[u]+1;
			dfs1(v);siz[u]+=siz[v];
			if(siz[v]>siz[son[u]]) son[u]=v;
		}
	}
	void dfs2(int u,int tp){
		top[u]=tp,dfn[u]=++tim;
		if(son[u]) dfs2(son[u],tp);
		for(int i=fir[u];i;i=nxt[i]) if(!dfn[to[i]]) dfs2(to[i],to[i]);
	}
	int arr[2][maxn];
	void update(int x,int d){for(int i=x;i<=n;i+=i&-i) arr[0][i]+=d,arr[1][i]+=d*x;}
	int getsum(int x){int s[2]={0};for(int i=x;i;i-=i&-i) s[0]+=arr[0][i],s[1]+=arr[1][i];return s[0]*(x+1)-s[1];}
	int Cover(int u,int v){
		while(top[u]!=top[v]){
			if(dep[top[u]]<dep[top[v]]) swap(u,v);
			update(dfn[top[u]],1),update(dfn[u]+1,-1);
			u=fa[top[u]];
		}
		if(u==v) return u;
		if(dep[u]<dep[v]) swap(u,v);
		update(dfn[v]+1,1),update(dfn[u]+1,-1);
		return v;
	}
	bool Query(int u,int v){
		while(top[u]!=top[v]){
			if(dep[top[u]]<dep[top[v]]) swap(u,v);
			if(getsum(dfn[u])-getsum(dfn[top[u]]-1)) return 1;
			u=fa[top[u]];
		}
		if(u==v) return 0;
		if(dep[u]<dep[v]) swap(u,v);
		return getsum(dfn[u])-getsum(dfn[v]);
	}
}
int Edge,u[maxm],v[maxm],P[maxn],mul[maxn];
LL fac[maxn],inv[maxn],Invn,ans;
bool vis[maxm];
inline int ksm(int a,int b){
	int s=1;
	for(;b;b>>=1,a=1ll*a*a%mod) if(b&1) s=1ll*s*a%mod;
	return s;
}
void FAC_INV(){
	fac[0]=fac[1]=inv[0]=inv[1]=P[0]=1;
	Invn=ksm(ksm(n,t),mod-2);
	for(int i=2;i<=n;i++) fac[i]=fac[i-1]*i%mod,inv[i]=(mod-mod/i)*inv[mod%i]%mod;
	for(int i=2;i<=n;i++) inv[i]=inv[i]*inv[i-1]%mod;
	for(int i=1;i<=n;i++) mul[i]=ksm(i,t),P[n-i]=1ll*mul[i]*Invn%mod;
}
int C(int n,int m){return fac[n]*inv[m]%mod*inv[n-m]%mod;}
inline int solve(int i){
	int ret=0;
	for(int j=0,k=1;j<=i;j++,k=-k) ret=(ret+1ll*k*C(i,j)*mul[n-j])%mod;
	return 1ll*ret*Invn%mod;
}
int main()
{
	//freopen("cactus.in","r",stdin);
	//freopen("cactus.out","w",stdout);
	read(n),read(m),read(t),read(w);
	for(int i=1;i<=n;i++) F[i]=i;
	for(int i=1;i<=m;i++){
		read(u[i]),read(v[i]);
		if(find(u[i])!=find(v[i])){
			vis[i]=1;
			Tree::line(u[i],v[i]),Tree::line(v[i],u[i]);
			F[find(u[i])]=find(v[i]);
		}
	}
	for(int i=1;i<=n;i++) if(!Tree::dfn[i]) Tree::dfs1(i),Tree::dfs2(i,i);
	FAC_INV();
	ans=1ll*(P[1]+(w?solve(1):0))*n%mod;
	Edge=solve(2);
	for(int i=1;i<=m;i++){
		if(!vis[i]){
			if(!Tree::Query(u[i],v[i])){
				ans=(ans-P[2]-(w?Edge:0))%mod;
				int pt=Tree::dep[u[i]]+Tree::dep[v[i]]-2*Tree::dep[Tree::Cover(u[i],v[i])]+1;
				ans=(ans+P[pt]+(w?solve(pt):0))%mod;
			}
		}
		else ans=(ans-P[2]-(w?Edge:0))%mod;
		printf("%lld\n",(ans+mod)%mod);
	}
    fprintf(stderr, "clock=%d\n", clock());
}