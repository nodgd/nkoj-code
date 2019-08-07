#include <cstdio>
#include <cstdlib>
using namespace std;
int m[1003],e[1003],f[4003];
int main()
{
    int n,i,j,k;
    scanf("%d",&n);
    for(i=1;i<=n ;i++)
        scanf("%d%d",&m[i],&e[i]);
    for(i=1;i<=n;i++)
        f[i]=999999999;
    f[0]=0;
    for(i=n;i>=1;i--)
        for(j=n+1-i;j>=1;j--)
            if(e[i]>=f[j-1]&&m[i]+f[j-1]<f[j])
                f[j]=m[i]+f[j-1];
    for(i=n;i>=1&&f[i]>999999990;i--);
    printf("%d",i);
    return 0;
}