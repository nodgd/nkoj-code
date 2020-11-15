#include <bits/stdc++.h>
using namespace std;
int dp[5005],c[5005];
int n,MOD,ans;
int main()
{
    cin>>n>>MOD;
    for (int i=1;i<=n;++i) if (i<=n/2+1) c[i]=i-2; else c[i]=n-i+1;
    dp[0]=1;
    for (int i=n;i>1;--i)
        for (int j=c[i]+1;j<=n;++j)
            (dp[j]+=dp[j-c[i]-1])%=MOD;
    for (int i=0;i<=n;++i) ans=(1LL*dp[i]*(n-i)+ans)%MOD;
    cout<<ans<<endl;
    return 0;
}