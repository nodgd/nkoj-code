#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;
typedef long long ll;
int n,q,opt[N],g[N],vis[N];
vector<int>f[N][2];
char ans[N];
void Set(int x)
{
    ans[x>>1]=(x&1)+'0';
    for(int y:f[x>>1][x&1]) Set(y);
}
void add(int x,int y)
{
    f[x>>1][x&1].push_back(y);
}
int main()
{
    scanf("%d%d",&n,&q);
    int res=n;
    for(int i=1;i<=q;i++)
    {
        int u,v;scanf("%d%d",&u,&v);
        if(!vis[u]&&!vis[v])
        {
            vis[u]=v;vis[v]=u;
            opt[u]=i<<1|1;
            opt[v]=i<<1;
            res--;
        }
        else if(vis[u]&&vis[v])
        {
            if(vis[u]==v)
                Set(opt[rand()&1?u:v]);
            else
            {
                add(opt[vis[u]],opt[v]);
                add(opt[vis[v]],opt[u]);
                int _u=vis[u],_v=vis[v];
                vis[_u]=vis[v];
                vis[_v]=vis[u];
                vis[u]=v;vis[v]=u;
            }
            opt[u]=i<<1;
            opt[v]=i<<1|1;
        }
        else if(vis[u])
        {
            Set(opt[vis[u]]);
            vis[vis[u]]=0;
            vis[u]=v;vis[v]=u;
            opt[u]=i<<1;
            opt[v]=i<<1|1;
        }
        else if(vis[v])
        {
            Set(opt[vis[v]]);
            vis[vis[v]]=0;
            vis[u]=v;vis[v]=u;
            opt[u]=i<<1;
            opt[v]=i<<1|1;
        }
        g[i]=res;
    }
    for(int i=1;i<=n;i++)
        if(vis[i])
    {
        Set(opt[i]);
        vis[vis[i]]=0;
        vis[i]=0;
    }
    for(int i=1;i<=q;i++)
        printf(i==q?"%d\n":"%d ",g[i]);
    for(int i=1;i<=q;i++) putchar(ans[i]);
    putchar('\n');
}
