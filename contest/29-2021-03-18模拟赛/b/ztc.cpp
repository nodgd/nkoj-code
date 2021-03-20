#include<stdio.h>
#define mod 998244353

int a[1000002],c[1000002],Last[1000002],Next[1000002],inv[1000002],s[1000002],n,ans=0;

void dfs(int p){
	for(int i=Last[p];i;i=Next[i])dfs(i),ans=(ans+(1ull*(mod+1-inv[c[p]])*s[i]+a[i]<<1)%mod*a[p]+(2ull*a[i]+s[i])*(mod+1-inv[c[p]])%mod*(n-s[i])+2ull*inv[c[p]]*inv[c[p]]%mod*s[p]%mod*(mod-s[i]))%mod,s[p]+=s[i],a[p]=(1ull*(mod+1-inv[c[p]])*s[i]+a[i]+a[p])%mod;
	s[p]++;
}

int main(){
	scanf("%d",&n);
	inv[1]=1;
	for(int i=2,j;i<=n;i++)scanf("%d",&j),c[j]++,Next[i]=Last[j],Last[j]=i,inv[i]=mod-1ull*inv[mod%i]*(mod/i)%mod;
	dfs(1);
	printf("%d\n",ans);
}
