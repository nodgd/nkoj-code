#include<iostream>
#include<cstdio>
#define ll long long
using namespace std;
int i,n,m,k[12];
ll d,x,y,ans;
void exgcd(ll a,ll b,ll &d,ll &x,ll &y)
{
    if (!b) d=a,x=1,y=0; 
    else exgcd(b,a%b,d,y,x),y=y-x*(a/b);
}
ll gcd(ll x,ll y) 
{
    return y?gcd(y,x%y):x;
}
ll lcm(ll x,ll y)
{
    return x*y/gcd(x,y);
}
void dfs(int t,ll cnt1,ll cnt2,ll x1,ll x2,ll p)
{
    if (x1>n||x2>n) return;
    if (t>m)
    {

        if (cnt1==0||cnt2==0) return;
        exgcd(x1,x2,d,x,y);
        if(d<0) x=-x,y=-y,d=-d; 
        if(d>1) return;
        x=(x%x2+x2)%x2;
        ans+=p*((1ll*n/x1-x)/x2+(x1*x<=n));
        return;
    }
    dfs(t+1,cnt1,cnt2,x1,x2,p);
    dfs(t+1,cnt1+1,cnt2,lcm(x1,k[t]),x2,-p);
    dfs(t+1,cnt1,cnt2+1,x1,lcm(x2,k[t]),-p);
}
int main()
{
    scanf("%d%d",&n,&m);
    for (int i=1;i<=m;i++) scanf("%d",&k[i]);
    k[++m]=n;
    dfs(1,0,0,1,1,1);
    printf("%lld",ans);
    return 0;
}