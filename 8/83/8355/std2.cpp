#include<bits/stdc++.h>
using namespace std;

int n,m,t;
int L,R[400005];
const int g=3,mo=998244353;
typedef long long LL;
LL qpow(LL a,LL b,LL mo){
	LL res=1,Pow=a;
	while(b){
		if(b&1) res=res*Pow%mo;
		Pow=Pow*Pow%mo;
		b>>=1;
	}
	return res;
}
int gpow[33000],gpow2[33000];
void NTT(int limit,int *A,int opt){
	for(int i=0;i<limit;i++) 
		if(i<R[i])
			swap(A[i],A[R[i]]);
    for(int lim=1;lim<limit;lim<<=1){
		int x=(mo-1)/(lim*2);
		int wn=(int)(1LL*gpow2[x/32768]*gpow[x%32768]%mo);
		if(opt==-1) wn=qpow(wn,mo-2,mo);
        for(int j=0;j<limit;j+=lim*2) {
            int w=1;
            for(int k=0;k<lim;k++) {
                int x=A[j+k],y=1LL*w*A[j+lim+k]%mo;
                A[j+k]=(x+y)%mo;
                A[j+lim+k]=(x-y+mo)%mo;
                w=1LL*w*wn%mo;
            }
        }
    }
	if(opt==-1){
	    int inv=qpow(limit,mo-2,mo);
	    for(int i=0;i<limit;i++)
	    	A[i]=1LL*A[i]*inv%mo;
	}
}
int a[40005],b[40005],ans[40005];
void mul(int *A,int *B,int *ANS,int n,int m){
	int limit=1,L=0;
	while(limit<=n+m) limit<<=1,L++;
	for(int i=0;i<=limit;i++) R[i]=(R[i>>1]>>1)|((i&1)<<(L-1));
	for(int i=0;i<=n;i++) a[i]=A[i];for(int i=n+1;i<=limit;i++) a[i]=0;
	for(int i=0;i<=m;i++) b[i]=B[i];for(int i=m+1;i<=limit;i++) b[i]=0;
	NTT(limit,a,1);
	NTT(limit,b,1);
	for(int i=0;i<=limit;i++) ans[i]=1LL*a[i]*b[i]%mo;
	NTT(limit,ans,-1);
	for(int i=0;i<=n+m;i++) ANS[i]=ans[i];
}
int fac[40005],invfac[40005];
int f[4005][4005],dp[4005][4005];
void cdq(int l,int r,int now){
	if(l==r){
		dp[now][l]=(dp[now][l]+1ll*dp[now-1][l]*l%mo)%mo;
		return;
	}
	int mid=l+r>>1;
	cdq(l,mid,now);

	int limit=1,L=0;
	while(limit<=(r-l+1)*2) limit<<=1,L++;
	for(int i=0;i<=limit;i++) R[i]=(R[i>>1]>>1)|((i&1)<<(L-1)),a[i]=b[i]=0;
	for(int i=l;i<=mid;i++) a[i-l]=1ll*dp[now][i]*invfac[i+now]%mo;
	for(int i=0;i<=r-l-1;i++) b[i]=1ll*dp[0][i]*invfac[i]%mo*(i+1)%mo;
	mul(a,b,a,mid-l+1,r-l);
	
	for(int i=mid+1;i<=r;i++) dp[now][i]=(dp[now][i]+1ll*a[i-l-1]*fac[i-1+now]%mo)%mo;
	cdq(mid+1,r,now);
}
int main()
{
	gpow[0]=1;gpow2[0]=1;
	for(int i=1;i<=32768;i++) gpow[i]=1LL*gpow[i-1]*3%mo;
	for(int i=1;i<=32768;i++) gpow2[i]=1LL*gpow2[i-1]*gpow[32768]%mo;
	
	n=2000;
	fac[0]=invfac[0]=1;
	for(int i=1;i<=n;i++) fac[i]=1ll*fac[i-1]*i%mo;
	invfac[n]=qpow(fac[n],mo-2,mo);
	for(int i=n-1;i;i--) invfac[i]=1ll*invfac[i+1]*(i+1)%mo;

	n=t=500,m=1000;	
	f[0][0]=1;
	for(int i=1;i<=n;i++){
		mul(f[i-1],invfac,f[i],i,i);
		for(int j=i+1;j<=n;j++) f[i][j]=0;
	}
	for(int i=1;i<=n;i++)
		for(int j=0;j<=i;j++)
			f[i][j]=1ll*f[i][j]*fac[j]%mo;
	
	for(int i=0;i<=n;i++) dp[0][i]=f[i][i];
	for(int j=1;j<=t;j++) cdq(0,n,j);
	
	int T;
	scanf("%d",&T);
	while(T--){
		scanf("%d%d%d",&n,&m,&t);
		if (t == 0) cout << f[n][m] << endl;
		else if (n + t == m) cout << dp[t][n] << endl;
		else {
			long long ans = 0;
			for (int i = 1; i < n; i++) 
				ans = (ans + (1ll * dp[t][i] * f[n - i - 1][m - i - t] % mo) * fac[m] % mo *invfac[i + t] % mo * invfac[m - i - t] % mo) % mo;
			cout << ans << endl;
		}
	}
	return 0;
} 
