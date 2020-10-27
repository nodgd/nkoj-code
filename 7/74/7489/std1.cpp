#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<queue>
using namespace std;
const int maxn=1e6+77;
long long f[maxn],list[maxn],n,m,s,t,cnt,d[maxn];
bool b[maxn];
struct A
{
    long long u,v,t;
}a[maxn];
struct E
{
    long long to,next,t,v;
}e[maxn*2];
struct C
{
    long long v,p;
}c[maxn];
int cmp(A x,A y)
{
    return x.t<y.t;
}
void add(long long u,long long v,long long t,long long val)
{
    e[++cnt].to=v; e[cnt].next=list[u]; list[u]=cnt; e[cnt].v=val; e[cnt].t=t;
}
long long gf(long long x)
{
    return f[x]==x?x:f[x]=gf(f[x]);
}
long long read()
{
    int res=0,zf=1;char c=getchar();
    while(!isdigit(c)) { if(c=='-') zf=-1; c=getchar(); }
    while(isdigit(c)) { res=res*10+c-'0'; c=getchar(); }
    return res*zf;
}
int mintree()
{
    long long mx=0,p=0;
    for(int i=1; i<=n; i++) f[i]=i;
/*  for(int i=1; i<=m; i++)
    {
        int u=gf(a[i].u),v=gf(a[i].v);
        if(u!=v)
        {
            if(gf(s)!=gf(t)) s=max(s,a[i].t);
            f[u]=v;
            if(++p>=n-1) break;
        }
    }*/
    for (long long i=1;i<=m;i++)
    {
//      printf("i=%lld\n",i);
        long long u=gf(a[i].u),v=gf(a[i].v);
//      printf("u=%lld f[u]=%lld v=%lld f[v]=%lld\n",a[i].u,u,a[i].v,v);
        if (u!=v)
        {
            if (gf(s)!=gf(t)) mx=a[i].t;//,cout<<i<<' '<<s<<' '<<gf(s)<<' '<<gf(t)<<' '<<p<<endl;
            f[u]=v; 
            p++;
            if (p==n-1) break;
        }
//      printf("\n");
    }
    return mx;
}
void spfa(int t)
{
    queue<long long> q;
    for(int i=1; i<=n; i++) d[i]=1e17;
    memset(b,0,sizeof(b));
    q.push(s); d[s]=0; b[s]=1;
    while(!q.empty())
    {
        int u=q.front(); q.pop();
        for(int i=list[u]; i; i=e[i].next)
        {
            int v=e[i].to;
            if(e[i].t<=t)
            {
                if(d[v]>d[u]+1ll*e[i].v)
                {
                    d[v]=d[u]+1ll*e[i].v;
//                  printf("%d",d[v]);
                    if(!b[v]) q.push(v),b[v]=1;
                }
            }
        }
        b[u]=0;
    }
}

int main()
{
    //freopen("running.in","r",stdin); 
    //freopen("running.out","w",stdout);
    n=read(); m=read();
    for(int i=1; i<=m; i++)
    {
        long long x,y,t,c;
        x=read(); y=read(); t=read(); c=read();
//      printf("%lld %lld %lld %lld\n",x,y,t,c);
        add(x,y,t,t*c); add(y,x,t,t*c);
        a[i].u=x; a[i].v=y; a[i].t=t;
    }
    s=read(); t=read();
    sort(a+1,a+m+1,cmp);
    long long mint=mintree();
    printf("%lld ",mint);
    spfa(mint);

    printf("%lld\n",d[t]);
    //fprintf(stderr, "clock=%d\n", clock());
}
