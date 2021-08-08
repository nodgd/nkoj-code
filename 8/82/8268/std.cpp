#include<bits/stdc++.h>
#define N 100005
using namespace std;
int T,num,m,h[N],cnt,top;
int n,dfn[N],low[N],s[N];
int siz[N][22][2],prt[N];
unsigned long long ans;
struct node {
    int to,next,val;
} e[N<<2];
struct edge {
    int x,y,val;
    bool operator<(edge a) const {
        return val>a.val;
    }
} a[N];
inline int read() {
    int s=0,f=0;
    char ch=getchar();
    while(ch<48||ch>57)f=(ch=='-'),ch=getchar();
    while(ch>47&&ch<58)s=(s<<1)+(s<<3)+(ch^48),ch=getchar();
    return f?-s:s;
}
map<int,int>mp[N];
void Addedge(int x,int y,int z) {
    e[++cnt]=(node) {y,h[x],z},h[x]=cnt;
    e[++cnt]=(node) {x,h[y],z},h[y]=cnt;
    mp[x][y]=mp[y][x]=z;
}
void Tarjan(int x,int fa) {
    dfn[x]=low[x]=++num,s[++top]=x;
    for(int i=h[x],y,mn; i; i=e[i].next)
        if(!dfn[y=e[i].to]) {
            Tarjan(y,x),low[x]=min(low[x],low[y]);
            if(low[y]>dfn[x])a[++cnt].x=x,a[cnt].y=y,a[cnt].val=mp[x][y],--top;
            else if(dfn[x]==low[y]) {
                mn=top,s[top+1]=x;
                for(int z=top-1; z; --z) {
                    if(mp[s[z]][s[z+1]]<mp[s[mn]][s[mn+1]])mn=z;
                    if(s[z]==y)break;
                }
                if(e[i].val<mp[s[mn]][s[mn+1]]) {
                    do a[++cnt].x=s[top],a[cnt].y=s[top+1],a[cnt].val=mp[s[top]][s[top+1]]+e[i].val,--top;
                    while(s[top+1]!=y);
                } else {
                    a[++cnt].x=x,a[cnt].y=y,a[cnt].val=e[i].val+mp[s[mn]][s[mn+1]];
                    do {
                        if(mn!=top)a[++cnt].x=s[top],a[cnt].y=s[top+1],a[cnt].val=mp[s[top]][s[top+1]]+mp[s[mn]][s[mn+1]];
                        --top;
                    } while(s[top+1]!=y);
                }
            }
        } else if(y!=fa)low[x]=min(low[x],dfn[y]);
}
int Getprt(int x) {
    return prt[x]==x?x:prt[x]=Getprt(prt[x]);
}
int main() {
    n=read(),m=read(),memset(h,cnt=0,sizeof(h)),memset(dfn,ans=0,sizeof(dfn));
    for(int i=1; i<=n; ++i)prt[i]=i,mp[i].clear();
    for(int i=1,x,y,z; i<=m; ++i)x=read(),y=read(),z=read(),Addedge(x,y,z);
    for(int i=1; i<=n; ++i)prt[i]=i;
    Tarjan(1,cnt=0),sort(a+1,a+cnt+1);
    for(int i=1; i<=n; ++i)prt[i]=i;
    for(int i=1; i<=n; ++i)for(int j=0; j<=20; ++j)siz[i][j][i>>j&1]=1,siz[i][j][(i>>j&1)^1]=0;
    for(int i=1; i<=cnt; ++i) {
        int x=Getprt(a[i].x),y=Getprt(a[i].y);
        for(int j=0; j<=20; ++j) {
            if(a[i].val>>j&1)ans+=(1ll*siz[x][j][0]*siz[y][j][0]+1ll*siz[y][j][1]*siz[x][j][1])*(1<<j);
            else ans+=(1ll*siz[x][j][1]*siz[y][j][0]+1ll*siz[y][j][1]*siz[x][j][0])*(1<<j);
            siz[x][j][0]+=siz[y][j][0],siz[x][j][1]+=siz[y][j][1];
        }
        prt[y]=x;
    }
    cout<<ans<<"\n";
    return 0;
}