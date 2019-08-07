#include <cstdio>
#include <cstdlib>
using namespace std;
int f[103][103],a[103][103];
int main()
{
    int m,n,i,j,k;
    scanf("%d%d",&m,&n);
    for(i=1;i<=n;i++)
        for(j=1;j<=m;j++)
            scanf("%d",&a[i][j]);
    for(i=1;i<=n;i++)
        for(j=1;j<=m;j++)
            for(k=0;k<=j;k++)
                if(f[i][j]<f[i-1][j-k]+a[i][k])
                    f[i][j]=f[i-1][j-k]+a[i][k];
    printf("%d",f[n][m]);
    return 0;
}