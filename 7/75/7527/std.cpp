#include <stdio.h>
#include <time.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

#pragma GCC optimize("O3")
#pragma G++ optimize("O3")
#include<stdio.h>
#include<string.h>
#include<algorithm>
#include<vector>
#define MAXN 1000005
#define MAXM 2000005
#define ll int
#define reg register ll
#define max(x,y) ((x>y)?(x):(y))
#define min(x,y) ((x<y)?(x):(y))
#define fo(i,a,b) for (reg i=a;i<=b;++i)
#define fd(i,a,b) for (reg i=a;i>=b;--i)
#define rep(i,a) for (reg i=last[a];i;i=nExt[i])

using namespace std;

ll last[MAXM],nExt[MAXM],tov[MAXM],id[MAXM];
ll dfn[MAXN],low[MAXN],stack[MAXN],where[MAXN],num[MAXN],xorval[MAXN];
ll n,m,tot,top,ans,sum,root=1,size;
bool bz[MAXN],cut[MAXN];
vector<ll>v[MAXN];

inline ll read()
{
    return read_int();

    ll x=0,f=1;char ch=getchar();
    while (ch<'0' || '9'<ch){if (ch=='-')f=-1;ch=getchar();}
    while ('0'<=ch && ch<='9')x=x*10+ch-'0',ch=getchar();
    return x*f;
}
inline void link(ll x,ll y,ll z){nExt[++tot]=last[x],last[x]=tot,tov[tot]=y,id[tot]=z;}
inline void tarjan(ll x)
{
    dfn[x]=low[x]=++tot,bz[x]=1,stack[++top]=x;ll flag=0;
    rep(i,x)if (!dfn[tov[i]])
    {
        tarjan(tov[i]),low[x]=min(low[x],low[tov[i]]);
        if (low[tov[i]]>=dfn[x])
        {
            ++flag,++sum;ll tmp,total=0,xorsum=0;
            if (x!=root || flag>1)cut[x]=1;
            do
            {
                tmp=stack[top--],v[sum].push_back(tmp),total+=num[tmp],xorsum^=xorval[tmp];
            }
            while (tmp!=tov[i]);
            v[sum].push_back(x);
            if (total==v[sum].size())ans^=xorsum;
        }
    }
    else
    {
        if (dfn[tov[i]]>dfn[x])continue;
        ++num[x],xorval[x]^=id[i];
        low[x]=min(low[x],dfn[tov[i]]);
    }
}
int main()
{
    n=read(),m=read();
    fo(i,1,m)
    {
        ll x=read(),y=read();
        link(x,y,i),link(y,x,i);
    }
    tot=0,tarjan(1);
    printf("%d\n",ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}