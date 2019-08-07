#include <cstdio>
#include <cstdlib>
using namespace std;
int hp[5001],ht[5001],lp[5001],lt[5001];
void _qst1(int l,int r)
{
    int i,j,m,t;
    i=l;
    j=r;
    m=(ht[i]+ht[j])>>1;
    while(i<=j)
    {
        while(ht[i]<m)i++;
        while(ht[j]>m)j--;
        if(i<=j)
        {
            t=ht[i];
            ht[i]=ht[j];
            ht[j]=t;
            t=hp[i];
            hp[i]=hp[j];
            hp[j]=t;
            i++;
            j--;
        }
    }
    if(i<r)_qst1(i,r);
    if(j>l)_qst1(l,j);
}
void _qst2(int l,int r)
{
    int i,j,m,t;
    i=l;
    j=r;
    m=(lt[i]+lt[j])>>1;
    while(i<=j)
    {
        while(lt[i]<m)i++;
        while(lt[j]>m)j--;
        if(i<=j)
        {
            t=lt[i];
            lt[i]=lt[j];
            lt[j]=t;
            t=lp[i];
            lp[i]=lp[j];
            lp[j]=t;
            i++;
            j--;
        }
    }
    if(i<r)_qst2(i,r);
    if(j>l)_qst2(l,j);
}
int main()
{
    int m,n,i,j,ans=0;
    scanf("%d%d",&n,&m);
    for(i=1;i<=n;i++)
        scanf("%d",&hp[i]);
    for(i=1;i<=n;i++)
        scanf("%d",&ht[i]);
    for(i=1;i<=m;i++)
        scanf("%d",&lp[i]);
    for(i=1;i<=m;i++)
        scanf("%d",&lt[i]);
    _qst1(1,n);
    _qst2(1,m);
    i=1;
    j=1;
    while(i<=n&&j<=m)
    {
        while(ht[i]<lt[j])i++;
        while(ht[i]>lt[j])j++;
        if(ht[i]==lt[j]&&hp[i]==lp[j])
        {
            ans++;
            i++;
            j++;
        }
        else
        {
            i++;
        }
    }
    printf("%d",ans);
    return 0;
}