#include<cstring>
#include<cstdio>
#include<queue>
#include<algorithm>
#include<set>
#include<cmath>
using namespace std;
typedef long long LL;
const LL MAXK=1000000;
const LL MOD=1e9+7;

LL CM[MAXK+10],CK[MAXK+10],inv[MAXK+10];
LL extgcd(LL a,LL b,LL &x,LL &y)
{
    LL d=a;
    if(b!=0)
    {
        d=extgcd(b,a%b,y,x);
        y-=(a/b)*x;
    }
    else { x=1; y=0; }
    return d;
}
//快速幂
//求x^n%mod
LL powMod(LL x,LL n,LL mod)
{
    LL res=1;
    while(n>0)
    {
        if(n&1) res=res*x % mod;
        x=x*x % mod;
        n>>=1;
    }
    return res;
}
//求逆元
//a和ｍ应该互质
LL modInverse(LL a,LL m)
{
    LL x,y;
    extgcd(a,m,x,y);
    return (m+x%m)%m;
}
LL n,m,k;
void init()
{
    CM[0]=1;
    for(LL i=0;i<=k-1;i++)
        CM[i+1]=CM[i]*(m-i) %MOD *inv[i+1] % MOD;
    CK[0]=1;
    for(LL i=0;i<=k-1;i++)
        CK[i+1]=CK[i]*(k-i) %MOD *inv[i+1] % MOD;
}
LL f(LL n,LL k)
{
    LL ans = 0;
    LL flag=1;
    for(LL i=k;i>=1;i--)
    {
        ans = (flag * CK[i] % MOD * i % MOD * powMod(i-1,n-1,MOD) % MOD +ans + MOD ) % MOD;
        flag*=-1;
    }
    ans = ans*CM[k]%MOD;
    return ans;
}
int main()
{
    for(LL i=1;i<=MAXK;i++) inv[i]=modInverse(i,MOD);
    LL t;
    scanf("%lld",&t);
    for(LL tt=1;tt<=t;tt++)
    {
        scanf("%lld%lld%lld",&n,&m,&k);
        init();
        printf("Case #%lld: %lld\n",tt,f(n,k)%MOD);
    }
    return 0;
}