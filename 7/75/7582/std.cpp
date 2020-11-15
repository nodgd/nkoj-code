#include<iostream>
#include<cstdio>
#include<algorithm>
#include<cstring>
#include<cstdlib>
#include<vector>
#include<set>
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned un;
typedef std::pair<ll,ll> pll;
typedef std::pair<int,int> pii;
typedef std::vector<int> Poly;
typedef std::string str;
ll read(){ll f=1,x=0;char c=getchar();while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}while(c>='0'&&c<='9')x=x*10+c-'0',c=getchar();return f*x;}
int max(int a,int b){return a>b?a:b;}
int min(int a,int b){return a<b?a:b;}
bool umax(ll& a,ll b){if(b>a)return a=b,1;return 0;}
bool umin(ll& a,ll b){if(b<a)return a=b,1;return 0;}
bool umax(int& a,int b){if(b>a)return a=b,1;return 0;}
bool umin(int& a,int b){if(b<a)return a=b,1;return 0;}
int abs(int x){return x>0?x:-x;}
/**********/
#define MAXN 200011
int a[MAXN],n;
bool check(int k)
{
	//printf("Check %d\n",k);
	for(int d=1;d<n;++d)
	{
		//printf("Check n+d=%d,a[n+d]=%d, %d,%d;%d,%d\n",n+d,a[n+d], a[n-d]>k,a[n-d+1]>k,a[n+d-1]>k,a[n+d]>k);
		if((a[n-d]>k&&a[n-d+1]>k)||(a[n+d-1]>k&&a[n+d]>k))return 1;
		else if((a[n-d]<=k&&a[n-d+1]<=k)||(a[n+d-1]<=k&&a[n+d]<=k))return 0;
	}
	int c=0;
	for(int i=1;i<n+n;++i)c+=(a[i]<=k);
	return c<n;
}
int main()
{
	n=read();
	for(int i=1;i<n+n;++i)a[i]=read();
	int l=1,r=2*n-1;
	while(l<r)
	{
		int mid=(l+r)>>1;
		if(check(mid))l=mid+1;
		else r=mid;
	}
	printf("%d\n",l);
	return 0;
}
