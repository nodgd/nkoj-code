#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_S = 5000 + 5;
const int P = 998244353;

int N, S, ans;
int id[MAX_N], cnt[MAX_N];
int f[MAX_N][MAX_N];
int fac[MAX_S], c[MAX_S][MAX_S];

int main() {
    scanf("%d", &S);
    for (int i = 1, x; i <= S; i ++) {
        scanf("%d", &x);
        if (!id[x]) id[x] = ++ N;
        cnt[id[x]] ++;
    }

    S = N;
    for (int i = 1; i <= N; i ++) {
        S = max(S, cnt[i]);
    }
    c[0][0] = 1;
    for (int i = 1; i <= S; i ++) {
        c[i][0] = 1;
        for (int j = 1; j <= i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
    
    f[0][0] = 1, f[0][1] = 1;
    for (int i = 1; i <= N; i ++) {
        // printf("cnt[%d]=%d\n", i, cnt[i]);
        for (int j = i; j >= 1; j --) {
            for (int s = j; s <= N; s ++) {
                int &ff = f[j][s];
                for (int t = 1; t <= cnt[i] && t <= s; t ++) {
                    ff = (ff + 1ll * f[j - 1][s - t] * c[cnt[i] - 1][t]) % P;
                    if (t < s) ff = (ff + 1ll * f[j - 1][s - t - 1] * c[cnt[i] - 1][t]) % P;
                }
            }
        }
        // printf("i=%d, f=\n", i);
        // for (int j = 0; j <= i; j ++) {
        //     printf("    j=%d:  ", j);
        //     for (int s = 0; s <= N; s ++) {
        //         printf("%d,", f[j][s]);
        //     }
        //     printf("\n");
        // }
        // printf("\n");
    }
    fac[0] = 1;
    for (int i = 1; i <= S; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    for (int j = 0; j <= N; j ++) {
        for (int s = j; s <= N - j; s ++) {
            // printf("j=%d, s=%d, f=%d\n", j, s, f[j][s]);
            int t = 1ll * fac[j] * fac[N - j] % P;
            t = 1ll * t * f[j][s] % P;
            t = 1ll * t * c[N - j - 1][s - 1] % P;
            ans += t, ans -= ans >= P ? P : 0;
            // printf("j=%d, s=%d, f=%d  t=%d, ans=%d\n", j, s, f[j][s], t, ans);
        }
    }
    for (int i = 1; i <= N; i ++) {
        ans = 1ll * ans * fac[cnt[i]] % P;
    }
    printf("%d\n", ans);
    // fprintf(stderr, "clock=%d\n", clock());
    return 0;
}