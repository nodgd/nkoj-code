#include <cstdio>
#include <cstdlib>
using namespace std;
int x[1005],y[1005],next[1005],last[2005],N,M=0,f[2005];
int main()
{
    int i,j,k;
    scanf("%d",&N);
    for(i=1;i<=N;i++)
    {
        scanf("%d%d",&x[i],&y[i]);
        if(y[i]>M)M=y[i];
        next[i]=last[y[i]];
        last[y[i]]=i;
	}
    for(j=1;j<=M;j++)
    {
        f[j]=f[j-1];
        for(i=last[j];i>0;i=next[i])
            if(f[j]<f[x[i]-1]+y[i]-x[i]+1)
                f[j]=f[x[i]-1]+y[i]-x[i]+1;
	}
    printf("%d",f[M]);
    return 0;
}