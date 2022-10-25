// By xianggl
#include <bits/stdc++.h>
#define ri register int
#define ll long long
using namespace std;
const int Mod=998244353;
inline int add(int x,int y) {
	x+=y;
	if(x>=Mod)x-=Mod;
	return x;
}
int main() {
	// freopen("count10.in","r",stdin);
	// freopen("count10.out","w",stdout);
	int n;
	scanf("%d",&n);
	vector<int>a(n);
	for(ri i=0;i<n;i++)scanf("%d",&a[i]);
	int Block=1<<8;
	vector<vector<int>>dp(Block,vector<int>(Block));
	for(ri i=0;i<Block;i++)dp[0][i]=1;
	for(ri i=0;i<n;i++) {
		int p=a[i]%Block,q=a[i]/Block,t=0;
		for(ri j=p;;j=(j-1)&p) {
			t=add(t,dp[j][q]);
			if(j==0)break;
		}
		q=(Block-1)^q;
		for(ri j=q;;j=(j-1)&q) {
			dp[p][(Block-1)^j]=add(dp[p][(Block-1)^j],t);
			if(j==0)break;
		}
		printf("%d\n",t);
	}
	return 0;
}
