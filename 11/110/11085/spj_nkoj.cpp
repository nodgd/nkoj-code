#include <stdio.h>
#include <iostream>
#define F(i,j,k) for(int i=j;i<=k;i++)
#define pii pair<int,int>
#define mp make_pair
#define N 110
using namespace std;
int f[N],u[N*N],v[N*N],A[N],B[N],S[N],n,m,k,g[N][N];
int gf(int x){return x==f[x]?x:f[x]=gf(f[x]);}
string ss;
int main() {
	freopen("input.txt","r",stdin);
	scanf("%d%d%d",&n,&m,&k);
	F(i,1,n)f[i]=i;
	F(i,1,n)scanf("%d",&A[i]);
	F(i,1,n)scanf("%d",&S[i]);
	F(i,1,m)scanf("%d%d",&u[i],&v[i]),f[gf(u[i])]=gf(v[i]);
	F(i,1,n)g[gf(i)][A[i]]=1;
	F(i,1,n)if(!g[gf(i)][S[i]])n=0;
	
	fclose(stdin);
	freopen("output.txt","r",stdin);
	if(!n){
		cin>>ss;
		printf("%d\n",ss=="Impossible");
		return 0;
	}
	k=1;F(i,1,n)scanf("%d",&B[i]),k&=(A[i]==B[i]);
	if(!k)puts("0"),exit(0);
	while(1){
		F(i,1,n)B[i]=-1;
		k=1;F(i,1,n)scanf("%d",&B[i]),f[i]=(A[i]==B[i]),k&=(S[i]==B[i]);
//		F(i,1,n)fprintf(stderr,"%d:%d:%d%c",A[i],B[i],S[i]," \n"[i==n]);
		F(i,1,m){
			f[u[i]]|=(B[u[i]]==A[v[i]]);
			f[v[i]]|=(B[v[i]]==A[u[i]]);
		}
		F(i,1,n)if(!f[i])puts("0"),exit(0);
		F(i,1,n)A[i]=B[i];
		if(k)puts("1"),exit(0);
	} 
	puts("0"),exit(0);
}
