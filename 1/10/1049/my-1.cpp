#include <cstdio>
#include <cstdlib>
using namespace std;
int a[20005],f[20005];
int main()
{
    int i,j,m,n,t,ans=-999999999;
    scanf("%d%d",&m,&n);
    for(i=1;i<n;i++)
        scanf("%d",&a[i]);
    for(j=2;j<=m;j++)
    {
        for(i=1;i<n;i++)
        {
            scanf("%d",&t);
            if(t>a[i])
                a[i]=t;
        }
    }
    for(i=1;i<n;i++)
    {
        f[i]=-999999999;
        if(a[i]>f[i])
            f[i]=a[i];
        if(f[i]<a[i]+f[i-1])
            f[i]=f[i-1]+a[i];
        if(f[i]>ans)
            ans=f[i];
    }
    printf("%d",ans);
    return 0;
}