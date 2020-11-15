#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#define Pr pair<int,int>
#define mp make_pair
using namespace std;
const int N=310,MOD=1e9+7;
vector<Pr> rec[N];
int f[N][N][N];
int n,m,ans;
void update(int &x,int y){x=(1LL*x+y+MOD+MOD)%MOD;}
void solve(){
	int sz,l,x;
	f[1][0][0]=1;
	for (int i=1;i<=n;++i){
		sz=rec[i].size();
		for (int p=0;p<sz;++p){
			l=rec[i][p].first; x=rec[i][p].second;
			for (int j=0;j<i;++j)
				for (int k=0;k<=max(0,j-1);++k){
					if (x==1){
						if (l<=j) f[i][j][k]=0;
					}
					else if (x==2){
						if (l<=k||j<l) f[i][j][k]=0;
					}
					else{
						if (k<l) f[i][j][k]=0;
					}
				}
		}
		if (i==n) break;
		for (int j=0;j<i;++j)
			for (int k=0;k<=max(j-1,0);++k){
				if (!f[i][j][k]) continue;
				update(f[i+1][j][k],f[i][j][k]);
				update(f[i+1][i][k],f[i][j][k]);
				update(f[i+1][i][j],f[i][j][k]);
			}
	}
	ans=0;
	for (int j=0;j<n;++j)
		for (int k=0;k<=max(0,j-1);++k)
			update(ans,f[n][j][k]);
	ans=1LL*ans*3%MOD;
}

int main(){
	int l,r,x;
	scanf("%d%d",&n,&m);
	for (int i=1;i<=m;++i){
		scanf("%d%d%d",&l,&r,&x);
		rec[r].push_back(mp(l,x));
	}
	solve();
	printf("%d\n",ans);
}