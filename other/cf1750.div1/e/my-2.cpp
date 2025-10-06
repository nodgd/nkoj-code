#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 200000 + 5;

int T, N, M;
char a[MAX_N];
int f[MAX_N], g[MAX_N], s[MAX_N], s_top;
i64 bc[MAX_N << 1], bs[MAX_N << 1], sf;
i64 sum_p, ans;

void bit__modify(int pos, i64 vc, i64 vs) {
    sf += vs;
    for (int i = pos + N + 1; i <= M; i += i & -i) {
        bc[i] += vc, bs[i] += vs;
    }
}
void bit__query(int pos, i64 &rc, i64 &rs) {
    for (int i = pos + N + 1; i >= 1; i -= i & -i) {
        rc += bc[i], rs += bs[i];
    }
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        scanf("%s", a + 1);
        M = N << 1 | 1;
        f[0] = g[0] = 0;
        for (int i = 1; i <= N; i ++) {
            f[i] = f[i - 1] + (a[i] == '(' ? 1 : -1);
            g[i] = f[i] * 2 - i;
        }
        for (int i = 1; i <= M; i ++) {
            bc[i] = bs[i] = 0;
        }
        sf = sum_p = ans = 0;
        s[s_top = 1] = 0;
        bit__modify(f[0], 1, f[0]);
        for (int i = 1; i <= N; i ++) {
            for (; s_top && g[s[s_top]] > g[i];) {
                int j = s[s_top --];
                sum_p -= 1ll * j * (j - (s_top ? s[s_top] - 1 : 0));
            }
            if (1) {
                i64 c = 0, s = 0;
                bit__query(f[i], c, s);
                ans += sf - s * 2;
                ans += f[i] * (c * 2 - i);
                printf("    ans=%lld\n", ans);
                ans += 1ll * i * (i - s_top - 1);
                ans -= sum_p; 
                printf("i=%d, c=%lld,s=%lld, sf=%lld,sum_p=%lld, ans=%lld\n", i, c, s, sf, sum_p, ans);
            }
            sum_p += 1ll * i * (i - (s_top ? s[s_top] - 1 : 0));
            s[++ s_top] = i;
            bit__modify(f[i], 1, f[i]);
        }
        printf("%lld\n", ans);
        return 0;
    }
    return 0;
}