#include<bits/stdc++.h>
using namespace std;const int N=1e5+5;
int ans,n,a[N],cnt,tmp[N],rt[N];vector<int>e[N];
inline void add(int x,int y){e[x].push_back(y);e[y].push_back(x);}
namespace SGT
{
    struct val
    {
        int up,dn;
        inline void upd(const val&x){up=max(up,x.up),dn=max(dn,x.dn);}
    }t[N<<7];int ls[N<<7],rs[N<<7],tot;
    void update(int&rt,int l,int r,int p,const val&now)
    {
        if(!rt)rt=++tot;t[rt].upd(now);
        if(l==r)return;int mid=(l+r)>>1;
        p<=mid?update(ls[rt],l,mid,p,now):update(rs[rt],mid+1,r,p,now);
    }
    val query(int rt,int l,int r,int ql,int qr)
    {
        if(!rt||(ql<=l&&r<=qr))return t[rt];
        int mid=(l+r)>>1;val res={0,0};
        if(ql<=mid)res.upd(query(ls[rt],l,mid,ql,qr));
        if(mid<qr)res.upd(query(rs[rt],mid+1,r,ql,qr));
        return res;
    }
    int merge(int x,int y)
    {
        if(!x||!y)return x|y;t[x].upd(t[y]);
        ans=max({ans,t[ls[x]].up+t[rs[y]].dn,t[ls[y]].up+t[rs[x]].dn});
        ls[x]=merge(ls[x],ls[y]);rs[x]=merge(rs[x],rs[y]);return x;
    }
}
using namespace SGT;
void dfs(int u,int f)
{
    update(rt[u],1,cnt,a[u],{1,1});
    for(int v:e[u])
    {
        if(v==f)continue;dfs(v,u);
        rt[u]=merge(rt[u],rt[v]);
        int up=query(rt[v],1,cnt,1,a[u]-1).up,dn=query(rt[v],1,cnt,a[u]+1,cnt).dn;
        update(rt[u],1,cnt,a[u],{up+1,dn+1});ans=max({ans,up+1,dn+1});
    }
}
int main()
{
    scanf("%d",&n);
    for(int i=1;i<=n;++i)scanf("%d",a+i),tmp[i]=a[i];
    sort(tmp+1,tmp+n+1);cnt=unique(tmp+1,tmp+n+1)-tmp-1;
    for(int i=1;i<=n;++i)a[i]=lower_bound(tmp+1,tmp+cnt+1,a[i])-tmp;
    for(int i=1,u,v;i<n;++i)scanf("%d%d",&u,&v),add(u,v); 
    dfs(1,0);printf("%d\n",ans);
    return 0;
}