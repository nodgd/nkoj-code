#include <cstdio>
#include <cstdlib>
#include <cmath>
using namespace std;
const int maxp=2005,maxd=205,maxn=505,maxm=200005;
const double eps=1e-10;
int Mm,D;
bool pF[maxp];
int N,p[maxd],q[maxd];
double lnp[maxd];
int S,E,M,Q[maxn],way[maxn],fLow;
int x[maxm],y[maxm],z[maxm],next[maxm],last[maxn];
double w[maxm],dis[maxn],cOst;
bool F[maxn];
void _qst(int l,int r)
{
    int i,j,m,t;
    i=l;j=r;
    m=p[(i+j)>>1];
    while(i<=j)
    {
        while(p[i]<m)i++;
        while(p[j]>m)j--;
        if(i<=j)
        {
            t=p[i];p[i]=p[j];p[j]=t;
            t=q[i];q[i]=q[j];q[j]=t;
            i++;j--;
        }
    }
    if(i<r)_qst(i,r);
    if(l<j)_qst(l,j);
}
inline void _addpath(int a,int b,int c,double d)
{
    x[M]=a;y[M]=b;z[M]=c;w[M]=d;
    next[M]=last[a];last[a]=M++;
    x[M]=b;y[M]=a;z[M]=0;w[M]=0-d;
    next[M]=last[b];last[b]=M++;
}
bool _spfa()
{
    int j,t,head=1,bottom=0;
    for(j=1;j<=E;j++)dis[j]=-1e100;
    dis[S]=0;Q[0]=S;
    while(head!=bottom)
    {
        t=Q[bottom++];
        if(bottom>500)bottom=0;
        F[t]=false;
        for(j=last[t];j>0;j=next[j])
            if(z[j]>0&&dis[y[j]]+eps<dis[t]+w[j])
            {
                dis[y[j]]=dis[t]+w[j];
                way[y[j]]=j;
                if(F[y[j]]==false)
                {
                    F[y[j]]=true;
                    Q[head++]=y[j];
                    if(head>500)head=0;
                }
            }
    }
    return dis[E]>0;
}
void _change_flow()
{
    int i,t=999999999;
    for(i=E;i!=S;i=x[way[i]])
        if(t>z[way[i]])
            t=z[way[i]];
    fLow+=t;
    cOst-=dis[E]*(double)(t);
    for(i=E;i!=S;i=x[way[i]])
    {
        z[way[i]]-=t;
        z[way[i]^1]+=t;
    }
}
int main()
{
    int i,j,k;
    double t;
    scanf("%d%d",&Mm,&D);
    for(i=2,k=0;k<=D;i++)
        if(pF[i]==false)
        {
            p[++k]=i;
            for(j=i<<1;j<=2000;j+=i)
                pF[j]=true;
        }
    for(i=1;i<=D;i++)
        scanf("%d%d",&p[i+D],&q[i+D]);
    _qst(1,k=D<<1);
    for(i=2,N=1;i<=k;i++)
    {
        if(p[i]!=p[N])
        {
            p[++N]=p[i];
            q[N]=q[i];
        }
        else q[N]+=q[i];
    }
    for(i=N+1;i<=k;i++)p[i]=q[i]=0;
    S=N+N+1;E=S+1;M=2;
    for(i=1;i<=N;i++)
    {
        lnp[i]=log((double)(p[i]));
        _addpath(S,i,1,0);
        _addpath(i+N,E,1,0);
    }
    for(i=1;i<=N;i++)
        for(j=i+1;j<=N;j++)
        {
            t=(lnp[i]-lnp[j])*(double)(q[i]-q[j]);
            if(t>0)_addpath(i,j+N,1,t),_addpath(j,i+N,1,t);
        }
    cOst=0;
    for(i=1;i<=N;i++)cOst+=lnp[i]*(double)(q[i]);
    for(cOst*=2;_spfa()==true;_change_flow());
    printf("%.4lf\n",cOst/2);
    return 0;
}