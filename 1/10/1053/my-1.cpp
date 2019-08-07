#include <cstdio>
#include <cstdlib>
using namespace std;
int main()
{
    int i,n,x,j=0,k,p;
    scanf("%d%d",&x,&n);
    k=x;
    for(i=1;i<=n;i++)
    {
        scanf("%d",&p);
        if(x-p>=0&&x-p<k)
        {
            k=x-p;
            j=i;
        }
    }
    if(j!=0)
        printf("%d %d",j,k);
    else
        printf("0 %d",x);
    return 0;
}