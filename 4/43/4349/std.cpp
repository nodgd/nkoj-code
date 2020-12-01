#include<cstdio>
#include<cstring>
#include<cmath>
#include<algorithm>
using namespace std;
const int N=530005,mod=1000000007;
int h,ans,l[N],r[N],p[N],s[N]={1},is[N],sum[N][2];
int fastpow(int a,int x){
	int res=1;
	while(x){
		if(x&1){
			res=1LL*res*a%mod;
		}
		x>>=1;
		a=1LL*a*a%mod;
	}
	return res;
}
void dfs(int u){
	s[u]=1LL*s[u>>1]*u%mod;
	is[u]=1LL*u*fastpow(s[u],mod-3)%mod;
	if((u<<1)>=(1<<h)){
		l[u]=r[u]=u;
		return;
	}
	dfs(u<<1);
	dfs(u<<1|1);
	l[u]=l[u<<1],r[u]=r[u<<1|1];
}
int calc(int l1,int r1,int l2,int r2){
	for(int i=l2;i<=r2;i++){
		int t=p[i-(1<<(h-1))+1]+(1<<(h-1))-1,val=1LL*s[i]*s[t]%mod;
		while(t>>1){
			sum[t>>1][t&1]=(sum[t>>1][t&1]+val)%mod;
			t>>=1;
		}
	}
	int res=0;
	for(int i=l1;i<=r1;i++){
		int t=p[i-(1<<(h-1))+1]+(1<<(h-1))-1,val=1LL*s[i]*s[t]%mod;
		while(t>>1){
			res=(res+1LL*val*sum[t>>1][~t&1]%mod*is[t>>1])%mod;
			t>>=1;
		}
	}
	for(int i=l2;i<=r2;i++){
		int t=p[i-(1<<(h-1))+1]+(1<<(h-1))-1;
		while(t>>1){
			sum[t>>1][t&1]=0;
			t>>=1;
		}
	}
	return res;
}
void solve(int u){
	if((u<<1)>=(1<<h)){
		return;
	}
	ans=(ans+1LL*is[u]*calc(l[u<<1],r[u<<1],l[u<<1|1],r[u<<1|1]))%mod;
	solve(u<<1);
	solve(u<<1|1);
}
int main(){
	scanf("%d",&h);
	for(int i=1;i<=(1<<(h-1));i++){
		scanf("%d",&p[i]);
	}
	dfs(1);
	solve(1);
	printf("%d\n",ans);
	return 0;
}