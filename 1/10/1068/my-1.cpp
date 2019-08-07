#include <cstdio>
#include <cstdlib>
using namespace std;
int ans=999999999,a[105],b[105],f[105][105],sum[105],N;
void _DP()
{
    int i,j,k;
    for(i=1;i<=N;i++)f[0][i]=0;
    for(i=1;i<=N;i++)sum[i]=sum[i-1]+b[i];
    for(k=1;k<N;k++)
        for(i=1;i+k<=N;i++)
        {
            f[k][i]=999999999;
            for(j=0;j<k;j++)
                if(f[k][i]>f[j][i]+f[k-j-1][i+j+1])
                    f[k][i]=f[j][i]+f[k-j-1][i+j+1];
            f[k][i]+=sum[i+k]-sum[i-1];
		}
    if(ans>f[N-1][1])ans=f[N-1][1];
}
int main()
{
    int i,j,k,t;
    scanf("%d",&N);
    for(i=1;i<=N;i++)
        scanf("%d",&a[i]);
    for(i=1;i<N;i++)
    {
        for(j=1;j<=N;j++)b[j]=a[j];
        t=b[i];b[i]=b[i+1];b[i+1]=t;
        _DP();
	}
    printf("%d",ans);
    return 0;
}