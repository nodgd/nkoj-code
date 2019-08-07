#include <cstdio>
#include <cstdlib>
using namespace std;
int f[100002],a[51];
int main()
{
    int n,t,i,j;
    scanf("%d%d",&n,&t);
    f[0]=0;
    for(j=1;j<=t;j++)
        f[j]=999999999;
    for(i=1;i<=n;i++)
    {
        scanf("%d",&a[i]);
        for(j=a[i];j<=t;j++)
            if(f[j]>f[j-a[i]]+1)
                f[j]=f[j-a[i]]+1;
    }
    for(j=t;f[j]>=99999999;j--);
    printf("%d",f[j]);
    return 0;
}