#include <bits/stdc++.h>

using namespace std;

const int MAX_T = 1000 + 5;
const int MAX_N = 11 + 5;
const int MAX_C = 20 + 5;
const int MAX_M = 100000 + 5;
const int P = 10007;

int T, N, C, M, m[MAX_N];
int co[MAX_C][MAX_M];
char is_prime[MAX_M];
int pn, prime[MAX_M];
int mu[MAX_M], cmu[MAX_C][MAX_M][MAX_N];
int f[MAX_N];
struct Task {
    int N, C, M, m[MAX_N];
    void read() {
        scanf("%d%d", &N, &C);
        C -=2, M = 100000;
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &m[i]);
            M = min(M, -- m[i]);
        }
        ::N = max(::N, N);
        ::C = max(::C, C);
        ::M = max(::M, M);
    }
    void load() {
        ::N = N, ::C = C, ::M = M;
        for (int i = 1; i <= N; i ++) {
            ::m[i] = m[i];
        }
    }
} task[MAX_T];

int main() {
    scanf("%d", &T);
    for (int k = 1; k <= T; k ++) {
        task[k].read();
    }
    // init: co
    for (int i = 0; i <= M; i ++) {
        co[0][i] = 1;
    }
    for (int j = 1; j <= C; j ++) {
        int *c0 = co[j], *c1 = co[j - 1];
        for (int i = j; i <= M; i ++) {
            c0[i] = c0[i - 1] + c1[i - 1];
            c0[i] -= c0[i] >= P ? P : 0;
        }
    }
    // init: mu
    for (int i = 2; i <= M; i ++) {
        is_prime[i] = 1;
    }
    mu[1] = 1;
    for (int i = 2; i <= M; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= pn && i * prime[j] <= M; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j]) {
                mu[i * prime[j]] = -mu[i];
            } else {
                mu[i * prime[j]] = 0;
                break;
            }
        }
    }
    // init: cmu
    for (int c = 0; c <= C; c ++) {
        for (int d = 1; d <= M; d ++) {
            int (*s)[MAX_N] = cmu[c], t = co[c][d - 1];
            for (int e = 1; d * e <= M; e ++) {
                s[d * e][0] += t * mu[e];
            }
        }
    }
    // init: cmupo
    for (int c = 0; c <= C; c ++) {
        for (int e = 1; e <= M; e ++) {
            int *c0 = cmu[c][e], *c1 = cmu[c][e - 1];
            c0[0] = (c0[0] % P + P) % P;
            for (int n = 1; n <= N; n ++) {
                c0[n] = c0[n - 1] * e % P;
            }
            for (int n = 0; n <= N; n ++) {
                c0[n] += c1[n];
                c0[n] -= c0[n] >= P ? P : 0;
            }
        }
    }
    // solve
    for (int k = 1; k <= T; k ++) {
        task[k].load();
        int ans = 0, (*c)[MAX_N] = cmu[C];
        for (int e = C + 1, ee; e <= M; e = ee + 1) {
            ee = M;
            for (int i = 1; i <= N; i ++) {
                f[i] = 0;
            }
            f[0] = 1;
            for (int i = 1; i <= N; i ++) {
                int t = m[i] / e;
                ee = min(ee, m[i] / t);
                int a = (P - 1ll >> 1) * (t + 1) * t % P;
                int b = (m[i] + 1ll) * t % P;
                for (int j = i; j >= 1; j --) {
                    f[j] = (f[j] * b + f[j - 1] * a) % P;
                }
                f[0] = f[0] * b % P;
            }
            for (int i = 0; i <= N; i ++) {
                ans = (ans + f[i] * (c[ee][i] - c[e - 1][i] + P)) % P;
            }
        }
        printf("%d\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}