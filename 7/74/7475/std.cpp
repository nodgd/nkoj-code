#include <cstdio>
#include <cstring>
#include <iostream>
#include <ctime>

typedef long long ll;

using namespace std;
ll mod = 998244353LL ;
ll dp[2][1 << 24 | 5], getlen[1 << 24 | 5] ;
ll Mx, N, i, j, k, ans, fac = 1, now, t, pos ;

inline ll lowbit(ll x){return x & (-x) ; }
inline ll my_pow(ll a, ll b){
    ll res = 1 ;
    while(b){
        if(b & 1)res = (res * a) % mod ;
        a = (a * a) % mod ;
        b >>= 1 ;
    }
    return res ;
}
int main(){
    cin >> N >> mod; 
    N -- ; dp[0][0] = 1 ; Mx = 1 << N ;
    for(now = i = 1; i <= N ; now ^= 1, i ++){
        fill(dp[now], dp[now] + (1 << i), 0) ;
        for(j = 0; j < (1 << (i - 1)); j ++){
           dp[now][j << 1] = (dp[now][j << 1] + dp[now ^ 1][j]) % mod, pos = -1 ;
            for(k = i - 1; ~k ; k --){
                t = ((j >> k) << (k + 1)) | (1 << k) | (j & ((1 << k) - 1)) ;
                if(j & (1 << k)) pos = k ;
                if(~pos) t ^= (1 << (pos + 1)) ;
                dp[now][t] = (dp[now][t] + dp[now ^ 1][j]) % mod ;
            }
        }
    }
    for(i = 1; i < Mx; i ++) getlen[i] = getlen[i - lowbit(i)] + 1 ;
    for(i = 0; i < Mx; i ++) ans = ( ans + 1ll * dp[N & 1][i] * (getlen[i] + 1) ) % mod ;
    for(i = 1; i <= N + 1 ; i ++) fac = (fac * i) % mod ;
    ans = ans * my_pow(fac, mod - 2) % mod ;
    cout << ans << endl;
    fprintf(stderr, "clock=%d\n", clock());
    return 0 ;
}