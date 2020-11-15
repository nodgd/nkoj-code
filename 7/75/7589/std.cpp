#include<iostream>
#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<algorithm>
using namespace std;

typedef long long LL;

LL gcd(LL a,LL b)
{
    if (!b) return a;
    else return gcd(b,a%b);
}

void sim(LL &a,LL &b)
{
    LL d=gcd(a,b);a/=d;b/=d;
}

void solve(LL a,LL b,LL c,LL d,LL &p,LL &q)
{
    sim(a,b);sim(c,d);
    LL x=a/b+1,y=c/d+(c%d>0)-1;
    if (x<=y) p=x,q=1;
    else if (!a) p=1,q=d/c+1;
    else if (a<=b&&c<=d) solve(d,c,b,a,p,q),swap(p,q);
    else solve(a%b,b,c-d*(a/b),d,p,q),p+=q*(a/b);
}

int main()
{
    LL n,a,b,c,d,p,q;
    scanf("%lld", &n);
    while (n--)
    {
        scanf("%lld%lld%lld%lld",&a,&b,&c,&d);
        solve(a,b,c,d,p,q);
        printf("%lld %lld\n",p,q);
    }
    return 0;
}