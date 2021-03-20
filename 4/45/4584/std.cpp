#include<stdio.h>
#include<algorithm>
#include<cstring>
#define MAXN 2005
#define ll long long
using namespace std;
const int mod=998244353;

int ksm(int a,int b){
	int ans=1;
	while(b){
		if(b&1)ans=(ll)ans*a%mod;
		b>>=1;a=(ll)a*a%mod;
	}
	return ans;
}

void add(int &a,int b){a+=b;a-=a<mod?0:mod;}
void sub(int &a,int b){a-=b;a+=a<0?mod:0;}
void mul(int &a,int b){a=(ll)a*b%mod;}

int N,A,B,p,q;
int f[MAXN],g[MAXN],h[MAXN][MAXN],powp[MAXN],powq[MAXN];

int main(){
	int i,j,t,tmp;
	scanf("%d%d%d",&N,&A,&B);
	t=ksm(B,mod-2);
	p=(ll)A*t%mod;q=(ll)(B-A)*t%mod;
	
	powp[0]=powq[0]=1;
	for(i=1;i<=N;i++){
		powp[i]=(ll)powp[i-1]*p%mod;
		powq[i]=(ll)powq[i-1]*q%mod;
	}
	
	h[0][0]=1;
	for(i=1;i<=N;i++){
		h[i][0]=1;
		for(j=1;j<=i;j++){
			add(h[i][j],(ll)h[i-1][j]*powq[j]%mod);
			add(h[i][j],(ll)h[i-1][j-1]*powp[i-j]%mod);
		}
	}

	for(i=1;i<=N;i++){
		g[i]=1;
		for(j=1;j<i;j++)sub(g[i],(ll)g[j]*h[i][j]%mod);
	}
	
	for(i=2;i<=N;i++){
		for(j=1;j<i;j++){
			tmp=f[j];add(tmp,f[i-j]);
			add(tmp,(ll)(j-1)*j/2);
			add(tmp,(ll)(i-j)*j%mod);
			mul(tmp,(ll)g[j]*h[i][j]%mod);
			add(f[i],tmp);
		}
		tmp=i*(i-1)/2;
		mul(tmp,(ll)g[i]*h[i][i]%mod);
		add(f[i],tmp);
		tmp=1;sub(tmp,(ll)g[i]*h[i][i]%mod);
		f[i]=(ll)f[i]*ksm(tmp,mod-2)%mod;
	}
	
	printf("%d\n",f[N]);
}