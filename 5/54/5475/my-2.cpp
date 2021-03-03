#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 40000 + 5;
const int INF32 = 1e9;

int N, K, a[MAX_N], f[2][MAX_N];

struct BitArray {
    int l, r, res, c[MAX_N];
    BitArray() { l = 1, r = 0, res = 0; }
    inline int query_d(int x) {
        register int t = 0;
        for (register int j = x - 1; j >= 1; j -= j & -j) t += c[j];
        return t;
    }
    inline int query_u(int x) {
        register int t = r - l + 1;
        for (register int j = x; j >= 1; j -= j & -j) t -= c[j];
        return t;
    }
    inline void modify(int x, register int t) {
        for (register int j = x; j <= N; j += j & -j) c[j] += t;
    }
    void move_to(int ql, int qr) {
        for (; ql < l; res += query_d(a[l - 1]), l --, modify(a[l], 1));
        for (; r < qr; res += query_u(a[r + 1]), r ++, modify(a[r], 1));
        for (; l < ql; modify(a[l], -1), l ++, res -= query_d(a[l - 1]));
        for (; qr < r; modify(a[r], -1), r --, res -= query_u(a[r + 1]));
    }
} b;

void solve(int L, int R, int l, int r, int* f1, int* f0) {
    int I = L + R >> 1, pos = -1;
    f1[I] = INF32;
    if (b.l <= l + r >> 1) {
        for (int i = l; i <= I && i <= r; i ++) {
            b.move_to(i, I);
            if (f1[I] > f0[i - 1] + b.res) {
                f1[I] = f0[i - 1] + b.res, pos = i;
            }
        }
    } else {
        for (int i = min(I, r); i >= l; i --) {
            b.move_to(i, I);
            if (f1[I] > f0[i - 1] + b.res) {
                f1[I] = f0[i - 1] + b.res, pos = i;
            }
        }
    }
    if (L < I) solve(L, I - 1, l, pos, f1, f0);
    if (I < R) solve(I + 1, R, pos, r, f1, f0);
}
int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        b.move_to(1, i);
        f[1][i] = b.res;
    }
    for (int k = 2; k <= K; k ++) {
        solve(k, N, k, N, f[k & 1], f[~k & 1]);
    }
    printf("%d\n", f[K & 1][N]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}