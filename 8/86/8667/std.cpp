#include<bits/stdc++.h>
template <typename _Tp>void read(_Tp &x){
	char ch(getchar());bool f(false);while(!isdigit(ch))f|=ch==45,ch=getchar();
	x=ch&15,ch=getchar();while(isdigit(ch))x=x*10+(ch&15),ch=getchar();
	if(f)x=-x;
}
template <typename _Tp,typename... Args>void read(_Tp &t,Args &...args){read(t);read(args...);}
const int N=300005;
typedef long long ll;
bool pr[N];int n,p[N],pos,mu[N];
void sieve(){
	mu[1]=1;
	for(int i=2;i<N;++i){
		if(!pr[i])p[++pos]=i,mu[i]=-1;
		for(int j=1;j<=pos&&i*p[j]<N;++j){
			pr[i*p[j]]=true;
			if(i%p[j]==0){mu[i*p[j]]=0;break;}
			mu[i*p[j]]=-mu[i];
		}
	}
}
ll calc(int a,int b){
	if(a<b)std::swap(a,b);
	ll ans=0;for(int d=1;a*d<=n;++d)for(int i=1;i*a*d<n;++i)ans+=mu[d]*(n-i*a*d)/(b*d);
	return ans;
}
void solve(ll L,ll R,ll l,ll r,int a,int b){
	if(r<=L||l>R)return;
	if(l+1==r)return printf("%d ",a),void();
	int mid=a+b;ll x=calc(a,mid);
	solve(L,R,l,l+x+1,a,mid);
	solve(L,R,l+x+1,r,mid,b);
}
int main(){
	sieve();
	int a,b;read(a,b,n);
	ll L,R;read(L,R);
	solve(L,R,1,calc(a,b)+2,a,b);
	if(calc(a,b)+2<=R)printf("%d",b);
	printf("\n");
	return 0;
}