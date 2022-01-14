#include<bits/stdc++.h>
using namespace std;
int i,j,k,n,m,t,res,it=1;
bitset<205> a[205][205],b[205],c,sb;
struct SB{
	int a,b,c,d;
	bool operator<(const SB x)const{
		return (a==x.a)?((b==x.b)?((c==x.c)?(d>x.d):(c<x.c)):(b<x.b)):(a<x.a);
	}
}s[100500];
int main() {
	ios::sync_with_stdio(0);
	cin>>n>>m;
	res=n*n*n*n-m;
	for(i=1;i<=m;i++)cin>>s[i].a>>s[i].b>>s[i].c>>s[i].d;
	sort(s+1,s+m+1);
	for(i=1;i<=n;i++){
		for(j=1;j<=n;j++)b[j].set();
		for(j=1;j<=n;j++){
			c.set();
			for(k=1;k<=n;k++){
				if(i==1)a[j][k].set();
				sb=(a[j][k]&b[k]&c);
				while(it<=m&&s[it]<(SB){i,j,k,-1}){
					int l=s[it].d;
					t=sb._Find_next(l);
					if(t<=n)res--,a[j][k][t]=b[k][t]=c[t]=0;
					a[j][k][l]=b[k][l]=c[l]=1;
					for(;l<=n;l++)sb[l]=0;
					it++;
				}
				t=sb._Find_next(0);
				if(t<=n)res--,a[j][k][t]=b[k][t]=c[t]=sb[t]=0;
			}
		}
	}
	cout<<res;
}