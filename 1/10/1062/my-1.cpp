#include <cstdio>
#include <cstdlib>
using namespace std;
int av[102],aw[102],bv[102],bw[102],f[10002];
int main()
{
    int n,tot,i,j;
    scanf("%d%d",&n,&tot);
    for(i=1;i<=n;i++)
        scanf("%d%d%d%d",&aw[i],&av[i],&bw[i],&bv[i]);
    for(j=0;j<=tot;j++)
        f[j]=0;
    for(i=1;i<=n;i++)
        for(j=tot;j>=1;j--)
        {
            if(j>=aw[i]&&f[j]<f[j-aw[i]]+av[i])
                f[j]=f[j-aw[i]]+av[i];
            if(j>=bw[i]&&f[j]<f[j-bw[i]]+bv[i])
                f[j]=f[j-bw[i]]+bv[i];
        }
    i=0;
    for(j=tot;j>=1;j--)
        if(i<f[j])
            i=f[j];
    printf("%d",i);
    return 0;
}