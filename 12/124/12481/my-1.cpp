#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_A = 1500 + 5;
const int MAX_F = 1500 * 1500 + 5;
const int P = 998244353;

int N, A, b[MAX_A];
i64 V, ans, f[MAX_F];

int main() {
    scanf("%d%lld", &N, &V);
    for (int i = 1; i <= N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        A = max(A, x);
        b[x] = max(b[x], y);
    }
    
    f[0] = 0;
    int la = 1, ma = 1, lw = 0;
    for (int a = 1; a <= A; a ++) {
        if (!b[a]) continue;
        int w = a * la;
        int i = lw + 1;
        for (; i <= w - 3; i += 4) {
            f[i    ] = f[i - ma    ] + b[ma];
            f[i + 1] = f[i - ma + 1] + b[ma];
            f[i + 2] = f[i - ma + 2] + b[ma];
            f[i + 3] = f[i - ma + 3] + b[ma];
        }
        for (; i <= w; i ++) {
            f[i] = f[i - ma] + b[ma];
        }
        i = a;
        for (; i <= w - 3; i += 4) {
            f[i    ] = max(f[i    ], f[i     - a] + b[a]);
            f[i + 1] = max(f[i + 1], f[i + 1 - a] + b[a]);
            f[i + 2] = max(f[i + 2], f[i + 2 - a] + b[a]);
            f[i + 3] = max(f[i + 3], f[i + 3 - a] + b[a]);
        }
        for (; i <= w; i ++) {
            f[i] = max(f[i], f[i - a] + b[a]);
        }
        lw = w;
        la = a;
        if (1ll * b[ma] * a < 1ll * b[a] * ma) ma = a;
    }
    fprintf(stderr, "clock=%d\n", clock());

    if (V <= lw) {
        for (int i = 0; i <= V; i ++) {
            ans = (ans + f[i]) % P;
        }
    } else {
        for (int i = 0; i <= lw - ma; i ++) {
            ans = (ans + f[i]) % P;
        }
        for (int i = 0; i < ma; i ++) {
            i64 l = lw - i;
            i64 c = (V - l) / ma;
            // f[l] .. f[l + ma * c]
            c %= P;
            ans = (ans + (f[l] % P) * (c + 1) + (c * (c + 1) >> 1) % P * b[ma]) % P;
        }
    }
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}