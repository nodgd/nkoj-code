#include <cstdio>
#include <cstdlib>
using namespace std;
int N,K,h[205],f[205][205];
void _qst(int l,int r)
{
    int i,j,m,t;
    i=l;j=r;
    m=h[(i+j)>>1];
    while(i<=j)
    {
        while(h[i]<m)i++;
        while(h[j]>m)j--;
        if(i<=j)
        {
            t=h[i];h[i]=h[j];h[j]=t;
            i++;j--;
		}
	}
	if(i<r)_qst(i,r);
	if(l<j)_qst(l,j);
}
int main()
{
    int i,j,k;
    scanf("%d%d",&N,&K);
    K+=3;
    if(N<K*2)
    {
        printf("-1\n");
        return 0;
	}
    if(N<(K<<1))
    {
    	printf("-1\n");
    	return 0;
    }
    for(i=1;i<=N;i++)
        scanf("%d",&h[i]);
    _qst(1,N);
    for(i=0;i<=N;i++)
        for(j=1;j<=K;j++)
            f[i][j]=999999999;
    for(i=1;i<=N;i++)
        for(j=1;j<=K;j++)
        {
    	    f[i][j]=f[i-1][j];
    	    if(i>=2&&f[i][j]>f[i-2][j-1]+(h[i]-h[i-1])*(h[i]-h[i-1]))
    	        f[i][j]=f[i-2][j-1]+(h[i]-h[i-1])*(h[i]-h[i-1]);
		}
    printf("%d\n",f[N][K]);
    /*for(i=0;i<=N;i++)
    {
        for(j=0;j<=K;j++)
            if(f[i][j]<999)
                printf("f[%d][%d]=%d ",i,j,f[i][j]);
        printf("\n");
	}*/
    return 0;
}