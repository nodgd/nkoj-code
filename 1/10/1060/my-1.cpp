#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cmath>
using namespace std;
int f[2001][1001];
int v[1001],w[1001];
int main()
{
    int i,j,k,n,t;
    scanf("%d%d",&t,&n);
    for(i=0;i<=t;i++)
        for(j=0;j<=n;j++)
            f[i][j]=0;
    for(j=1;j<=n;j++)
        scanf("%d",&v[j]);
    for(j=1;j<=n;j++)
        scanf("%d",&w[j]);
    for(j=1;j<=n;j++)
        for(i=0;i<=t;i++)
        {
            f[i][j]=f[i][j-1];
            for(k=1;k*v[j]<=i;k++)
                if(f[i-k*v[j]][j-1]+k*w[j]>f[i][j])
                    f[i][j]=f[i-k*v[j]][j-1]+k*w[j];
        }
    j=0;
    for(i=0;i<=t;i++)
        if(f[i][n]>j)
            j=f[i][n];
    printf("%d",j);
    return 0;
}