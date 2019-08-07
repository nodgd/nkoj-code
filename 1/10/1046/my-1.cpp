#include <cstdio>
#include <cstdlib>
using namespace std;
int  fath[20005],dis[20005],x[100005],y[100005],z[100005];
void _qst(int l,int r)
{
    int i,j,m,t;
    i=l;j=r;
    m=z[(i+j)>>1];
    while(i<=j)
    {
        while(z[i]>m)i++;
        while(z[j]<m)j--;
        if(i<=j)
        {
            t=z[i];z[i]=z[j];z[j]=t;
            t=x[i];x[i]=x[j];x[j]=t;
            t=y[i];y[i]=y[j];y[j]=t;
            i++;j--;
        }
    }
    if(i<r)_qst(i,r);
    if(l<j)_qst(l,j);
}
int _getfath(int i)
{
    int t;
    if(fath[i]!=i)
    {
        t=_getfath(fath[i]);
        dis[i]=(dis[i]+dis[fath[i]]+222222)%2;
        fath[i]=t;
    }
    return fath[i];
}
int main()
{
    int i,n,m,X,Y;
    scanf("%d%d",&n,&m);
    for(i=1;i<=n;i++)
        fath[i]=i;
    for(i=1;i<=m;i++)
        scanf("%d%d%d",&x[i],&y[i],&z[i]);
    _qst(1,m);
    for(i=1;i<=m;i++)
    {
        X=_getfath(x[i]);
        Y=_getfath(y[i]);
        if(X!=Y)
        {
            fath[X]=Y;
            dis[X]=(dis[x[i]]-dis[y[i]]+222223)%2;
        }
        else if(dis[x[i]]==dis[y[i]])
        {
            printf("%d",z[i]);
            i=0;
            break;
        }
    }
    if(i==m+1)printf("0");
    return 0;
}