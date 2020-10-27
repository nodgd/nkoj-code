#include<bits/stdc++.h>
using namespace std;
const int N=27,maxK=5e5+77;
int n;
double x[N];
int m,y[N];
int K,a[maxK],s[maxK],z[maxK];
double c[maxK];
inline double sqr(double x){return x*x;}
double pro[1<<10],f[110][110][1<<10];
inline void update(double &x,double y){y>x?x=y:0;}
int main()
{
	// freopen("test.in","r",stdin);
	// freopen("test.out","w",stdout);
	scanf("%d%d%d",&n,&m,&K);
	for(int i=0; i<n; i++)
		scanf("%lf",&x[i]),x[i]=(100+x[i])/100;
	for(int i=1; i<=m; i++)
		scanf("%d",&y[i]);
	for(int i=1; i<K; i++)
		scanf("%lf",&c[i]),c[i]=(100-c[i])/100;
	for(int i=1; i<=K; i++)
		scanf("%d%d%d",&a[i],&s[i],&z[i]);
	if(n==0){
		double ans=0;
		for(int i=1,lst=0; i<=K; i++)
		{
			double p=y[s[i]]*(lst?c[i-lst]:1),sco=a[i]*(1-sqr(max(0.0,1-p/z[i])));
			ans+=sco;
			if(sco<a[i]*0.64)
				lst=i;
		}
		printf("%.2lf\n",ans);
		return 0;
	}
	pro[0]=1;
	for(int i=1; i<1<<n; i++)
		for(int j=0; j<n; j++)
			if(i>>j&1)
			{
				pro[i]=pro[i^1<<j]*x[j];
				break;
			}
	memset(f,128,sizeof f);
	f[0][0][0]=0;
	for(int i=0; i<K; i++)
		for(int j=0; j<=i; j++)
			for(int s1=0;s1<1<<n;++s1)
				if(f[i][j][s1]>=0)
					for(int s2=s1;s2<1<<n;s2=(s2+1)|s1)
					{
						double p=y[s[i+1]]*(j?c[i+1-j]:1)*pro[s2^s1];
						double sco=a[i+1]*(1-sqr(max(0.0,1-p/z[i+1])));
						if(a[i+1]*0.64-sco>0)
							update(f[i+1][i+1][s2],f[i][j][s1]+sco);
						else
							update(f[i+1][j][s2],f[i][j][s1]+sco);
					}
	double ans=0;
	for(int j=0; j<=K; j++)
		for(int s1=0;s1<1<<n;s1++)
			ans=max(ans,f[K][j][s1]);
	printf("%.2lf\n",ans);
	return 0;
}