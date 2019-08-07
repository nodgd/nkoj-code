#include <cstdio>
#include <cstdlib>
using namespace std;
int h[102];
double mei[102],ma[102];
int main()
{
    int n,i,j;
    scanf("%d",&n);
    for(i=1;i<=n;i++)
    {
        scanf("%d",&h[i]);
        mei[i]=0.0;
        ma[i]=0.0;
    }
    mei[1]=100.0;
    ma[1]=mei[1]*h[1]/100;
    for(i=2;i<=n;i++)
    {
        ma[i]=ma[i-1];
        mei[i]=mei[i-1];
        if(mei[i-1]*h[i]/100>ma[i])
            ma[i]=mei[i-1]*h[i]/100.0;
        if(ma[i-1]*100/h[i]>mei[i])
            mei[i]=ma[i-1]*100.0/h[i];
        //printf("    %.2f    %.2f\n",mei[i],ma[i]);
    }
    printf("%.2f",mei[n]);
    return 0;
}