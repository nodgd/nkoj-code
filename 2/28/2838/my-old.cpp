#include <cstdio>
#include <cstdlib>
#include <map>
using namespace std;
const int maxn=100005;
int N,n;
long long x[maxn],sg[maxn],sd[maxn],sx[maxn],c[maxn];
void _getnum(long long &xx)
{
    char tt=getchar();
    while(tt<'0'||tt>'9')tt=getchar();
    for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
}
void _qst(int l,int r)
{
    int i,j;
    long long m,t;
    i=l;j=r;
    m=sx[(i+j)>>1];
    while(i<=j)
    {
        while(sx[i]<m)i++;
        while(sx[j]>m)j--;
        if(i<=j)
        {
            t=sx[i];sx[i]=sx[j];sx[j]=t;
            i++;j--;
        }
    }
    if(i<r)_qst(i,r);
    if(l<j)_qst(l,j);
}
int _bsearch(long long t)
{
    int l,r,mid;
    l=1;r=n;
    while(l<r)
    {
        mid=(l+r+1)>>1;
        if(sx[mid]>t)r=mid-1;
        else l=mid;
    }
    return l;
}
int main()
{
    int i,j,k;
    long long t,ans=0;
    scanf("%d",&N);
    for(i=1;i<=N;i++)
    {
        _getnum(x[i]);
        _getnum(t);
        sg[i]=sg[i-1]+t;
        _getnum(t);
        sd[i]=sd[i-1]+t;
    }
    for(i=1;i<=N;i++)sx[i]=sd[i-1]-x[i];
    _qst(1,N);
    for(i=2,n=1;i<=N;i++)if(sx[i]!=sx[n])sx[++n]=sx[i];
    for(i=1;i<=n;i++)c[i]=1e15;
    for(i=1;i<=N;i++)
    {
        k=_bsearch(sd[i-1]-x[i]);
        t=sg[i-1];
        for(j=k;j<=n;j+=(j&(-j)))
            if(c[j]>t)c[j]=t;
        k=_bsearch(sd[i]-x[i]);
        t=1e15;
        for(j=k;j>=1;j-=(j&(-j)))
            if(t>c[j])t=c[j];
        if(ans<sg[i]-t)ans=sg[i]-t;
    }
    printf("%lld\n",ans);
    return 0;
}