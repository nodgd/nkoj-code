#include <bits/stdc++.h>

using namespace std;

const int MAX_T = 1000 + 5;
const int MAX_N = 200000 + 5; 
const int P = 998244353;

int T, K, N, qn[MAX_T];
bool isp[MAX_N];
int pn, pr[MAX_N / 8];
int pw[MAX_N], ipw[MAX_N];
int pf[MAX_N], ipf[MAX_N];
int f[MAX_N], g[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
void init() {
    pw[0] = pw[1] = 1;
    for (int i = 2; i <= N; i ++) {
        isp[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (isp[i]) {
            pr[++ pn] = i;
            pw[i] = power_mod(i, K);
        }
        for (int j = 1; j <= pn && i * pr[j] <= N; j ++) {
            isp[i * pr[j]] = 0;
            pw[i * pr[j]] = 1ll * pw[i] * pw[pr[j]] % P;
            if (i % pr[j] == 0) break;
        }
    }
    pf[0] = 1;
    for (int i = 1; i <= N; i ++) {
        pf[i] = 1ll * pf[i - 1] * pw[i] % P;
    }
    ipf[N] = power_mod(pf[N], P - 2);
    for (int i = N; i >= 1; i --) {
        ipf[i - 1] = 1ll * ipf[i] * pw[i] % P;
        ipw[i] = 1ll * ipf[i] * pf[i - 1] % P;
    }
    ipw[0] = 1;
    // for (int i = 0; i <= N; i ++) {
    //     printf("i=%d, pw=%d, pf=%d, ipw=%d, ipf=%d\n", i, pw[i], pf[i], ipw[i], ipf[i]);
    //     assert(1ll * pw[i] * ipw[i] % P == 1);
    //     assert(1ll * pf[i] * ipf[i] % P == 1);
    // }
}

int main() {
    scanf("%d%d", &T, &K);
    K ++;
    for (int i = 1; i <= T; i ++) {
        scanf("%d", &qn[i]);
        N = max(N, qn[i]);
    }
    init();
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        int t = 1;
        for (int c = 0; i * c <= N; c ++) {
            for (int j = i * c; j <= N; j ++) {
                g[j] = (g[j] + 1ll * f[j - i * c] * t % P * ipf[c]) % P;
            }
            t = 1ll * t * ipw[i] % P;
        }
        for (int j = 0; j <= N; j ++) {
            f[j] = g[j], g[j] = 0;
        }
    }
    for (int i = 1; i <= T; i ++) {
        printf("%d\n", 1ll * f[qn[i]] * pf[qn[i]] % P);
    }
    return 0;
}