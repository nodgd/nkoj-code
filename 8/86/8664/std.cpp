#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int s;
ll n,f[150];
signed main(){
	// freopen("encourage.in", "r", stdin);
	// freopen("encourage.out", "w", stdout);
	scanf("%lld",&n);
	f[0]=f[1]=1;
	int t=1;
	while(f[t-1]+f[t]<=n) t++,f[t]=f[t-1]+f[t-2];
	ll m=n;s=t;
	for(int i=t;i>=1;i--) if(m>=f[i]) m-=f[i],s++;
	printf("%d\n",s);
	for(int i=t;i>=1;i--){
		if(n>=f[i]) printf("%d\n",(i&1)+1),n-=f[i];
		printf("%d\n",((i-1)&1)+3);
	}
	return 0;
}
