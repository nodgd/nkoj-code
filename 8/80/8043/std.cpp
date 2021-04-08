#include<bits/stdc++.h>
#define ll long long
using namespace std;
int getint()
{
    int i=0,f=1;char c;
    for(c=getchar();c!='-'&&(c<'0'||c>'9');c=getchar());
    if(c=='-')f=-1,c=getchar();
    for(;c>='0'&&c<='9';c=getchar())i=(i<<3)+(i<<1)+c-'0';
    return i*f;
}
int f(ll a,ll b,ll c,ll n)
{
    if(a>=c||b>=c)return f(a%c,b%c,c,n)^((((ll)n*(n+1)/2)&1)&(a/c&1))^((n+1&1)&(b/c&1));
    if(n<0||!a)return 0;
    ll m=((ll)a*n+b)/c;
    return ((n&1)&(m&1))^f(c,c-b-1,a,m-1);
}
int main()
{
    for(int T=getint();T;T--)
    {
        ll n=getint()-1,b=getint(),a=getint(),ans=0;
        for(int i=0;i<=60;i++)
            if(f(a,b,1ll<<i,n))ans|=(1ll<<i);
        printf("%lld\n",ans);
    }
}