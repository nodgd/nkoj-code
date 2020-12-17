#include<bits/stdc++.h>
using namespace std;
const int N=210;
int bel[N],a[N],b[N],n;
bool G[N][N],vis[N];
map<int,int> M;
bool isprime(int n) {
	if(n==1) return 0;
	for(int i=2;i*i<=n;i++)
		if(n%i==0) return 0;
	return 1;
}
bool find(int i) {
	for(int j=1;j<=n;j++)
		if(!vis[j]&&G[i][j]) {
			vis[j]=1;
			if(!bel[j]||find(bel[j])) { bel[j]=i;return 1; }
		}
	return 0;
}
int main(int argc, char* argv[]) {
    if (argc == 3) {
        freopen(argv[1], "r", stdin);
        freopen(argv[2], "wb", stdout);
    }
	cin>>n;
	for(int i=1,x;i<=n;i++) cin>>x,M[x]^=1,M[x+1]^=1;
	for(auto x:M)
		if(x.second) (x.first&1?a[++*a]:b[++*b])=x.first;
	int ans=0;
	for(int i=1;i<=*a;i++)
		for(int j=1;j<=*b;j++)
			if(isprime(abs(a[i]-b[j]))) G[i][j]=1;
	for(int i=1;i<=*a;i++) {
		memset(vis,0,sizeof(vis));
		ans+=find(i);
	}
	cout<<ans+(*a-ans)/2*2+(*b-ans)/2*2+(*a-ans)%2*3<<endl;
	return 0;
}