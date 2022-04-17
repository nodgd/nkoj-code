#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
const int N = 100000 + 5;

int read() {
    int x;
    scanf("%d", &x);
    return x;
}

int n,m,q,a[N];
ll f[N],dp[N];

signed main(){
	n=read(),m=read(),q=read();
	for(int i=1;i<=n;i++)
		a[i]=read();
	while(q--){
		int l=read(),r=read();
		ll w=0;
		f[l-1]=0;
		for(int i=l;i<=r;i++){
			if(i>=l+m)w=max(w,dp[i-m]);
			w=max(w,f[i-1]-a[i]),dp[i]=w+a[i],f[i]=max(f[i-1],dp[i]);
		}
		printf("%lld\n",f[r]);
	}
	return 0;
}