#include<bits/stdc++.h>
#define ll long long
#define re register
#define cs const

using std::cerr;
using std::cout;

cs int mod=1e9+7;

cs int N=1e5+7;
int p[N],pc;
bool mark[N];
int mu[N];

inline void linear_sieves(int lim){
	mu[1]=1;
	for(int re i=2;i<=lim;++i){
		if(!mark[i])p[++pc]=i,mu[i]=-1;
		for(int re j=1;i*p[j]<=lim;++j){
			mark[i*p[j]]=true;
			if(i%p[j])mu[i*p[j]]=-mu[i];
			else break;
		}
	}
} 

ll last,res;

inline ll solve(ll n){
	if(n==last)return res;last=n,res=0;
	for(int a=1;(ll)a*a*a<=n;++a){
		res+=3ll*(n/a/a-a)+1,res%=mod;
		for(int re b=a+1,lb=sqrt(n/a);b<=lb;++b)
		res+=6ll*(n/a/b-b)+3,res%=mod;
	}
	return res;
}

signed main(){
	ll n;scanf("%lld",&n);
	int lim=sqrt(n);linear_sieves(lim);
	ll ans=0;last=-1;
	for(int re i=1;i<=lim;++i)if(mu[i])ans+=mu[i]*solve(n/i/i),ans%=mod;
	n%=mod;
	ans=((n*n-ans)%mod+mod)%mod;
	cout<<ans<<"\n";
	return 0;
}