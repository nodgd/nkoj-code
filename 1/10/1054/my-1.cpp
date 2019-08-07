#include <cstdio>
#include <cstdlib>
using namespace std;
int main()
{
    int m,n,i,t=0,up,down,ans=0;
    scanf("%d%d",&n,&m);
    for(i=1;i<=n;i++)
    {
        scanf("%d%d",&down,&up);
        t+=up-down;
        if(t-m>ans)
            ans=t-m;
    }
    if(ans>0)
        printf("%d",ans);
    else
        printf("NO");
    return 0;
}