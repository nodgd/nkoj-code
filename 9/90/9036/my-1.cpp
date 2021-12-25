#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_M = 200000 + 5;

int T, N, M, n;
int fath[MAX_N], p[MAX_N];
i64 f[MAX_N], g[MAX_N];
i64 ans;

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
            f[i] = g[i] = 1e18;
        }
        for (int i = 1; i <= M; i ++) {
            int x, y;
            scanf("%d%d", &x, &y);
            x = get_fath(x);
            y = get_fath(y);
            if (x != y) {
                fath[x] = y;
            }
        }
        if (get_fath(1) == get_fath(N)) {
            printf("0\n");
        } else {
            p[n = 0] = -1e6;
            int k = get_fath(1);
            for (int i = 1; i <= N; i ++) {
                if (get_fath(i) == k) {
                    p[++ n] = i;
                }
            }
            p[++ n] = 1e6;
            f[k] = 0;
            for (int i = 1; i <= N; i ++) {
                int ki = get_fath(i);
                if (ki != k) {
                    int j = lower_bound(p + 1, p + 1 + n, i) - p;
                    int t = min(p[j] - i, i - p[j - 1]);
                    f[ki] = min(f[ki], 1ll * t * t);
                }
            }
            k = get_fath(N);
            n = 0;
            for (int i = 1; i <= N; i ++) {
                if (get_fath(i) == k) {
                    p[++ n] = i;
                }
            }
            p[++ n] = 1e6;
            for (int i = 1; i <= N; i ++) {
                int ki = get_fath(i);
                if (ki != k) {
                    int j = lower_bound(p + 1, p + 1 + n, i) - p;
                    int t = min(p[j] - i, i - p[j - 1]);
                    g[ki] = min(g[ki], 1ll * t * t);
                }
            }
            ans = 1e18;
            for (int i = 1; i <= N; i ++) {
                if (get_fath(i) == i) {
                    ans = min(ans, f[i] + g[i]);
                }
            }
            printf("%lld\n", ans);
        }
    }
    return 0;
}