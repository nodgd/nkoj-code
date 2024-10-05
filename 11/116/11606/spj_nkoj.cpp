#include<cstdio>
#include<cstdlib>
#include<algorithm>
using namespace std;
int mod;
int power(int x,int y){
	int res=1;
	while(y){
		if(y&1) res=1ll*res*x%mod;
		y=y/2;
		x=1ll*x*x%mod;
	}
	return res;
}
int n,m,u[105],v[105];
int f[105][105],ans;
long long k;
void WA(){
	printf("0\n");
	exit(0);
}
void AC(){
	printf("1\n");
	exit(0);
}
void check(int _mod){
	mod=_mod;
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++) f[i][j]=0;
	for(int i=1;i<=m;i++){
		f[u[i]][v[i]]--;f[v[i]][u[i]]--;
		f[u[i]][u[i]]++;f[v[i]][v[i]]++;
	}
	for(int i=1;i<=n;i++)
		for(int j=1;j<=n;j++)
			if(f[i][j]<0) f[i][j]+=mod;
	ans=1;
	for(int i=1;i<n;i++){
		int id=-1;
		for(int j=i;j<n;j++){
			if(f[j][i]){
				id=j;
				break;
			}
		}
		if(id==-1){
			ans=0;
			break;
		}
		if(id!=i){
			ans=mod-ans;
			swap(f[i],f[id]);
		}
		int nv=power(f[i][i],mod-2);
		for(int j=i+1;j<n;j++){
			int dv=1ll*(mod-f[j][i])*nv%mod;
			for(int k=i;k<n;k++)
				f[j][k]=(f[j][k]+1ll*dv*f[i][k])%mod;
		}
	}
	for(int i=1;i<n;i++) ans=1ll*ans*f[i][i]%mod;
	if(ans!=(k%mod)) WA();
}
int main(){
	freopen("INPUT.TXT","r",stdin);
	scanf("%lld",&k);
	freopen("OUTPUT.TXT","r",stdin);
	if(scanf("%d%d",&n,&m)!=2) WA();
	if(n>100||m>100) WA();
	for(int i=1;i<=m;i++){
		if(scanf("%d%d",&u[i],&v[i])!=2) WA();
		if(u[i]<1||v[i]>n||v[i]<1||v[i]>n) WA();
	}
	check(1000000009);
	check(1000000021);
	check(1000000033);
	AC();
	return 0;
}