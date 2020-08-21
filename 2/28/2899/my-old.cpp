#include <cstdio>
#include <cstdlib>
using namespace std;
const int maxn=500005,maxm=1000005;
int N,M,tot,h[maxn],c[maxn];
int x[maxm],y[maxm],next[maxm],last[maxm];
int fath[maxn],son[maxn],size[maxn],deep[maxn];
int anc[maxn],p[maxn];
int Z[maxn],Zf[maxn],Zp[maxn];
inline void _getnum(int &xx)
{
    char tt=getchar();
    while(tt<'0'||tt>'9')tt=getchar();
    for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
}
void _dfs1(int i,int fa)
{
    // int j;
    // fath[i]=fa;
    // deep[i]=deep[fa]+1;
    // size[i]=1;
    // for(j=last[i];j>0;j=next[j])
    // {
    //     if(y[j]==fa)continue;
    //     _dfs1(y[j],i);
    //     size[i]+=size[y[j]];
    //     if(size[son[i]]<size[y[j]])son[i]=y[j];
    // }

    int j,top=1;
    Z[0]=i;Zf[0]=fa;Zp[0]=last[i];
    while(top>0)
    {
        i=Z[--top];fa=Zf[top];j=Zp[top];
        if(size[i]==0)
        {
            fath[i]=fa;
            deep[i]=deep[fa]+1;
            size[i]=1;
        }
        for(;j>0;j=next[j])
        {
            if(y[j]==fa)continue;
            if(fath[y[j]]==0)
            {
                Z[top]=i;Zf[top]=fa;Zp[top++]=j;
                Z[top]=y[j];Zf[top]=i;Zp[top++]=last[y[j]];
                break;
            }
            else
            {
                size[i]+=size[y[j]];
                if(size[son[i]]<size[y[j]])son[i]=y[j];
            }
        }
    }
}
void _dfs2(int i,int ancc)
{
    // int j;
    // p[i]=++tot;
    // anc[i]=ancc;
    // if(son[i]>0)_dfs2(son[i],ancc);
    // for(j=last[i];j>0;j=next[j])
    //     if(y[j]!=fath[i]&&y[j]!=son[i])
    //         _dfs2(y[j],y[j]);

    int j,top=1;
    Z[0]=i;Zf[0]=ancc;Zp[0]=last[i];
    while(top>0)
    {
        i=Z[--top];ancc=Zf[top];j=Zp[top];
        if(p[i]==0)
        {
            p[i]=++tot;
            anc[i]=ancc;
            if(son[i]!=0)
            {
                Z[top]=i;Zf[top]=ancc;Zp[top++]=j;
                Z[top]=son[i];Zf[top]=ancc;Zp[top++]=last[son[i]];
                continue;
            }
        }
        for(;j>0;j=next[j])
            if(y[j]!=fath[i]&&y[j]!=son[i])
            {
                Z[top]=i;Zf[top]=ancc;Zp[top++]=next[j];
                Z[top]=y[j];Zf[top]=y[j];Zp[top++]=last[y[j]];
                break;
            }
    }
}
inline void _ask()
{
    int u,v,t,ans=0,j;
    _getnum(u);_getnum(v);
    while(anc[u]!=anc[v])
    {
        if(deep[anc[u]]<deep[anc[v]])t=u,u=v,v=t;
        for(j=p[u];j>0;j-=(j&(-j)))ans^=c[j];
        for(j=p[anc[u]]-1;j>0;j-=(j&(-j)))ans^=c[j];
        u=fath[anc[u]];
    }
    if(deep[u]<deep[v])t=u,u=v,v=t;
    for(j=p[u];j>0;j-=(j&(-j)))ans^=c[j];
    for(j=p[v]-1;j>0;j-=(j&(-j)))ans^=c[j];
    if(ans==0)puts("No");
    else puts("Yes");
}
inline void _change()
{
    int u,t,j;
    _getnum(u);_getnum(t);
    t^=h[u];
    for(j=p[u];j<=N;j+=(j&(-j)))c[j]^=t;
    h[u]^=t;
}
int main()
{
    int i,j,k;
    char tt;
    _getnum(N);
    for(i=1;i<=N;i++)_getnum(h[i]);
    for(i=j=1;i<N;i++)
    {
        _getnum(x[j]);_getnum(y[j]);
        next[j]=last[x[j]];last[x[j]]=j;j++;
        x[j]=y[j-1];y[j]=x[j-1];
        next[j]=last[x[j]];last[x[j]]=j;j++;
    }
    _dfs1(1,0);
    _dfs2(1,1);
    for(i=1;i<=N;i++)
        for(j=p[i];j<=N;j+=(j&(-j)))
            c[j]^=h[i];
    _getnum(M);
    for(i=1;i<=M;i++)
    {
        tt=getchar();
        while(tt!='Q'&&tt!='C')tt=getchar();
        if(tt=='Q')_ask();
        else _change();
    }
    return 0;
}
