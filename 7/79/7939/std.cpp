#include <bits/stdc++.h>
#define fo(i,a,b) for(int i=a;i<=b;++i)
#define fod(i,a,b) for(int i=a;i>=b;--i)
#define N 600005
#define LL long long
const double eps=1e-9,T=0.5;
using namespace std;
int n,q,a[N],rmq[20][N],mx,l2[N];
double ans,sm[N][51],s1[51];
int gmax(int l,int r)
{
	int m=l2[r-l+1];
	return (a[rmq[m][l]]>=a[rmq[m][r-(1<<m)+1]])?rmq[m][l]:rmq[m][r-(1<<m)+1];
}
void doit(int l,int r,int x)
{
	if(ans<eps) return;
	if(l>r) return;
	int w=gmax(l,r);
	if(a[w]>=x*T) ans*=(1-a[w]*1.0/x),doit(l,w-1,x),doit(w+1,r,x);
	else
	{
		fo(i,1,50) s1[i]-=(sm[r][i]-sm[l-1][i]);
	}
}
int main()
{
	cin>>n>>q;
	fo(i,1,19) l2[1<<i]=i;
	fo(i,2,N) if(!l2[i]) l2[i]=l2[i-1];
	fo(i,1,n) scanf("%d",&a[i]),mx=max(a[i],mx),rmq[0][i]=i;
	fo(i,1,n)
	{
		double v=a[i]*1.0/mx,v1=v;
		fo(j,1,50) sm[i][j]=sm[i-1][j]+v1,v1*=v;
	}
	fo(j,1,19)	
	{
		fo(i,1,n) rmq[j][i]=((i+(1<<j-1)>n||a[rmq[j-1][i]]>=a[rmq[j-1][i+(1<<j-1)]])?rmq[j-1][i]:rmq[j-1][i+(1<<j-1)]);
	}
	fo(i,1,q)
	{
		int l,r,x;
		fo(i,1,50) s1[i]=0;
		scanf("%d%d%d",&l,&r,&x);
		ans=1;
		doit(l,r,x);
		double sp=0,q=mx*1.0/x,vx=q;
		fo(i,1,50) sp+=s1[i]*vx/i,vx*=q;
		printf("%.10lf\n",(double)(1-ans*exp(sp)));
	}
    fprintf(stderr, "clock=%d\n", clock());
}