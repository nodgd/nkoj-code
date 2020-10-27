#include<bits/stdc++.h>
using namespace std;
#define mo 998244353
#define N 10000077
#define ll long long
int n,m;
ll fac[N];
ll unfac(ll x)
{
	ll res=1;
	for (int y=mo-2;y;y>>=1,x=x*x%mo)
		if (y&1)
			res=res*x%mo;
	return res; 
}
ll sqr(ll x){return x*x%mo;}
int main()
{
	// freopen("ball.in","r",stdin);
	// freopen("ball.out","w",stdout);
	fac[0]=1;
	for (int i=1;i<=N;++i)
		fac[i]=fac[i-1]*i%mo;
	int T;
	scanf("%d",&T);
	while (T--)
	{
		scanf("%d%d",&n,&m);
		printf("%lld\n",sqr(fac[n]*unfac(fac[n-m])%mo)*unfac(fac[m])%mo);
	}
	return 0;
}
