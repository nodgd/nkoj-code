#include <bits/stdc++.h>

using namespace std;

const int MAX_P = 1000000 + 5;
const int MAX_S = 32000 * 2 + 5;
const int MAX_K = 50 + 5;

int N, K, S;

char is_prime[MAX_P];
int pn, prime[MAX_P / 8];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = c * a;
        a = a * a;
    }
    return c;
}
namespace MasterDu {
    int sph[MAX_P], sph2[MAX_S], sph2vis[MAX_S];
    
    void init() {
        S = min(N, 1000000);
        for (int i = 2; i <= S; i ++) {
            is_prime[i] = 1;
        }
        sph[1] = 1;
        for (int i = 2; i <= S; i ++) {
            if (is_prime[i]) {
                prime[++ pn] = i;
                sph[i] = i - 1;
            }
            for (int j = 1; j <= pn && i * prime[j] <= S; j ++) {
                is_prime[i * prime[j]] = 0;
                if (i % prime[j]) {
                    sph[i * prime[j]] = sph[i] * (prime[j] - 1);
                } else {
                    sph[i * prime[j]] = sph[i] * prime[j];
                    break;
                }
            }
        }
        for (int i = 2; i <= S; i ++) {
            sph[i] += sph[i - 1];
        }
    }
    int calc_sph(int n) {
        if (n <= S) return sph[n];
        int k = N / n;
        if (sph2vis[k]) return sph2[k];
        int res = 1ll * n * (n + 1) >> 1;
        for (int i = 1, ii, t, s = 0, ss; i << 1 <= n; i = ii + 1, s = ss) {
            t = n / i, ii = n / t;
            ss = calc_sph(ii);
            res -= (t - 1) * (ss - s);
        }
        sph2[k] = res, sph2vis[k] = 1;
        return res;
    }
    void main() {
        init();
        calc_sph(N);
    }
}

namespace Min25 {
    int s[MAX_K];
    void init() {
        s[1] = 1;
        for (int i = 2; i <= K; i ++) {
            for (int j = i; j >= 1; j --) {
                s[j] = s[j - 1] + s[j] * j;
            }
        }
    }
    int get_power_sum(int n) {
        if (K == 0) return n;
        int res = 0;
        for (int j = 1; j <= K; j ++) {
            int t = 1, x = j + 1;
            for (int i = 0; i <= j; i ++) {
                int y = n + 1 - i;
                if (x > 1 && y % x == 0) y /= x, x = 1;
                t *= y;
            }
            res += s[j] * t;
        }
        return res;
    }

    int f1[MAX_S], f2[MAX_S];
    int g1[MAX_S], g2[MAX_S];
    inline int& f(int i) {
        return i <= S ? f1[i] : f2[N / i];
    }
    inline int& g(int i) {
        return i <= S ? g1[i] : g2[N / i];
    }
    void main() {
        init();
        fprintf(stderr, "clock1=%d\n", clock());
        S = sqrt(N);
        int SP = upper_bound(prime + 1, prime + 1 + pn, S) - prime - 1;
        for (int j = 1; j <= S; j ++) {
            f1[j] = get_power_sum(j);
            f2[j] = get_power_sum(N / j);
            g1[j] = j;
            g2[j] = N / j;
        }
        fprintf(stderr, "clock2=%d\n", clock());
        for (int i = 1; i <= SP; i ++) {
            int p = prime[i], pk = power_mod(p, K);
            for (int j = 1; j <= S; j ++) {
                f2[j] -= f(N / (j * p)) * pk;
                g2[j] -= g(N / (j * p));
            }
            for (int j = S; j >= p; j --) {
                f1[j] -= f1[j / p] * pk;
                g1[j] -= g1[j / p];
            }
        }
        fprintf(stderr, "clock3=%d\n", clock());
        for (int i = SP; i >= 1; i --) {
            int p = prime[i], pk = power_mod(p, K);
            for (int j = 1; j <= S/* && p * p <= N / j*/; j ++) {
                int tg = 1, tf = pk;
                for (int pc = p; 1ll * j * pc <= N; pc = min(1ll * pc * p, N + 1ll)) {
                    g2[j] += f(N / (j * pc)) * tg;
                    f2[j] += f(N / (j * pc)) * tf;
                    tg *= pk, tf *= pk;
                }
            }
            for (int j = S; j >= 1/* && p * p <= j*/; j --) {
                int tg = 1, tf = pk;
                for (int pc = p; pc <= j; pc = min(1ll * pc * p, N + 1ll)) {
                    g1[j] += f1[j / pc] * tg;
                    f1[j] += f1[j / pc] * tf;
                    tg *= pk, tf *= pk;
                }
            }
        }
    }
}

int main() {
    scanf("%d%d", &N, &K);
    MasterDu::main();
    fprintf(stderr, "clock=%d\n", clock());
    Min25::main();
    fprintf(stderr, "clock=%d\n", clock());
    int ans = 0;
    for (int i = 2, ii, t; i <= N; i = ii + 1) {
        t = N / i, ii = N / t;
        int a = Min25::g(ii) - Min25::g(i - 1);
        int b = MasterDu::calc_sph(t) * 2 - 1;
        ans += a * b;
    }
    printf("%u\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}