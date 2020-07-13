#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;

int N;
int pn, prime[505];
bool is_prime[505];
int psm[505], pbg[505]; //psm[x]: x的小质数集合;    pbg[x]: x的大质数，没有大质数就是1

i64 P, ans;
i64 fsm[261];   //fsm[S]: 从2~n中选一些，它们的小质数构成集合S
i64 gsm[261];   //gsm[T]: 从1~m中选一些，它们的小质数集合构成T
i64 f[2][261][261];

void init_prime() {
    int n = max(N, 22);
    for (int i = 2; i <= n; i ++) {
        is_prime[i] = true;
    }
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
        }
        for (int j = 1; j <= pn && i * prime[j] <= n; j ++) {
            is_prime[i * prime[j]] = false;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    for (int i = 1; i <= n; i ++) {
        int t = i;
        for (int j = 1; j <= 8; j ++) {
            if (t % prime[j] == 0) {
                psm[i] |= 1 << j - 1;
                while (t % prime[j] == 0) {
                    t /= prime[j];
                }
            }
        }
        pbg[i] = t;
    }
}

void init_fsm() {
    fsm[0] = 1;
    for (int S = 1; S < 256; S ++) {
        i64 t = 1;
        for (int i = 2; i <= N; i ++) {
            if (pbg[i] == 1 && (S & psm[i]) == psm[i]) {
                t <<= 1;
                t -= t >= P ? P : 0;
            }
        }
        for (int T = S - 1 & S; T != S; T = T - 1 & S) {
            t -= fsm[T];
        }
        t = (t % P + P) % P;
        fsm[S] = t;
    }
}
void init_gsm(int m) {
    gsm[0] = 2;
    for (int S = 1; S < 256; S ++) {
        i64 t = 1;
        for (int i = 1; i <= m; i ++) {
            if ((S & psm[i]) == psm[i]) {
                t <<= 1;
                t -= t >= P ? P : 0;
            }
        }
        for (int T = S - 1 & S; T != S; T = T - 1 & S) {
            t -= gsm[T];
        }
        t = (t % P + P) % P;
        gsm[S] = t;
    }
}

void run_dp() {
    for (int S0 = 0; S0 < 256; S0 ++) {
        for (int S1 = 0; S1 < 256; S1 ++) {
            if ((S0 & S1) == 0) {
                f[0][S0][S1] = (i128) fsm[S0] * fsm[S1] % P;
            }
        }
    }
    for (int i = 9, last_m = -1; i <= pn; i ++) {
        int pi = prime[i];
        int m = N / pi;
        if (m != last_m) {
            last_m = m;
            init_gsm(m);
        }
        int msm = 0;    //msm: 1 ~ N/prime[i] 的小质数集合的并集
        for (int v = 1; v <= m; v ++) {
            msm |= psm[v];
        }
        for (int S0 = 0; S0 < 256; S0 ++) {
            for (int S1 = 0; S1 < 256; S1 ++) {
                if ((S0 & S1) == 0) {
                    i64 tf = f[~i & 1][S0][S1];
                    f[~i & 1][S0][S1] = 0;
                    if (tf) {
                        f[i & 1][S0][S1] = (f[i & 1][S0][S1] + tf * 3) % P;
                        for (int T = msm; T; T = T - 1 & msm) {
                            i64 t = tf * gsm[T] % P;    //gsm <= 2^21 - 1，乘法不会爆long long
                            if ((T & S1) == 0) {
                                i64 &nf = f[i & 1][S0 | T][S1];
                                nf += t;
                                nf -= nf >= P ? P : 0;
                            }
                            if ((T & S0) == 0) {
                                i64 &nf = f[i & 1][S0][S1 | T];
                                nf += t;
                                nf -= nf >= P ? P : 0;
                            }
                        }
                    }
                }
            }
        }
    }
    int i = N < 23 ? 0 : pn & 1;
    for (int S0 = 0; S0 < 256; S0 ++) {
        for (int S1 = 0; S1 < 256; S1 ++) {
            if ((S0 & S1) == 0) {
                ans += f[i][S0][S1];
                ans -= ans >= P ? P : 0;
            }
        }
    }
    printf("%lld\n", ans);
}

int main() {
    scanf("%d%lld", &N, &P);
    init_prime();
    init_fsm();
    run_dp();
    return 0;
}