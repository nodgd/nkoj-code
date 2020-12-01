#include <stdio.h>
#include <iostream>
#include <algorithm>
#include <cstring>
#define Rint register int
using namespace std;
const int Q=3005;
int f[Q][Q];
int a[Q];
int X[Q],Y[Q];
const int MOD=1e9+7;
inline int add(Rint a,Rint b)
{a+=b;return a>=MOD?a-MOD:a;}
inline int mul(Rint a,Rint b)
{return 1LL*a*b%MOD;}
int x,y;
const int i2=(MOD+1)/2;
int main()
{
//	freopen("saber.in","r",stdin);
//	freopen("saber.out","w",stdout);
	int n,m;
	cin>>n>>m;
	for(int i=1;i<=n;i++)
		cin>>a[i];
	for(int i=1;i<=m;i++){
		cin>>X[i]>>Y[i];
		if(X[i]>Y[i])swap(X[i],Y[i]);
	}
	for(Rint i=1;i<n;i++)
		for(Rint j=i+1;j<=n;j++)
			f[i][j]=1;
	for(Rint p=m-1;p>=0;--p){
		if(X[p+1]==Y[p+1])continue;
		x=X[p+1],y=Y[p+1];
		int rea=mul(i2,add(f[x][y],f[y][x]));
		for(Rint j=1;j<=n;j++)
			f[x][j]=mul(i2,add(f[x][j],f[y][j])),f[y][j]=f[x][j];
		for(Rint i=1;i<=n;i++)
			f[i][x]=mul(i2,add(f[i][x],f[i][y])),f[i][y]=f[i][x];
		f[x][x]=f[y][y]=0;
		f[y][x]=f[x][y]=rea;
	}
	int als=0,pi=1;
	for(Rint i=1;i<=n;i++)
		for(Rint j=i+1;j<=n;j++)
			if(a[i]<a[j])als=add(als,f[j][i]);
			else als=add(als,f[i][j]);
	for(int i=1;i<=m;i++)pi=mul(pi,2);
	printf("%d\n",mul(pi,als));
	return 0;
}