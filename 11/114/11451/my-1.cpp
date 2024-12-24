#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef vector<i64> v64;
const int MAX_N = 200000 + 5;
const i64 INF64 = 1e18;

int N, K;
int a[MAX_N];
i64 s[MAX_N];

void merge(v64 &c, const v64 &a, const v64 &b) {
    int na = a.size(), nb = b.size();
    c.clear(), c.resize(na + nb - 1, -INF64);
    for (int i = 0, j = 0; i < na && j < nb; ) {
        c[i + j] = a[i] + b[j];
        if (i + 1 < na && (j + 1 >= nb || a[i + 1] - a[i] >= b[j + 1] - b[j])) {
            i ++;
        } else {
            j ++;
        }
    }
}
void insert(v64 &a, i64 b) {
    int na = a.size();
    a.push_back(-INF64);
    for (int i = na; i >= 1 && a[i] < a[i - 1] + b; i --) {
        a[i] = a[i - 1] + b;
    }
}
void update(v64 &b, const v64 &a) {
    int na = a.size();
    for (int i = 0; i < na; i ++) {
        b[i] = max(b[i], a[i]);
    }
}
void solve(int l, int r, v64 f[5][5]) {
    if (r - l + 1 < 8) {
        static i64 g[10][10];
        for (int i = 0; i < K && i <= r - l + 1; i ++) {
            g[0][0] = 0;
            int p0 = p0 = l + i - 1;
            for (int p = l + i; p <= r; p ++) {
                for (int k = 0; k * K <= p - p0; k ++) {
                    g[p - p0][k] = -INF64;
                    if (k * K < p - p0) g[p - p0][k] = g[p - p0 - 1][k];
                    if (k) g[p - p0][k] = max(g[p - p0][k], g[p - K - p0][k - 1] + s[p]);
                }
            }
            for (int j = 0; j < K && i + j <= r - l + 1; j ++) {
                for (int k = 0; k * K <= r - l + 1 - i - j; k ++) {
                    f[i][j].push_back(g[r - j - p0][k]);
                }
            }
        }
    } else {
        int mid = l + r >> 1;
        v64 f1[5][5], f2[5][5], f3;
        solve(l, mid, f1);
        solve(mid + 1, r, f2);
        for (int i = 0; i < K; i ++) {
            for (int j = 0; j < K; j ++) {
                merge(f[i][j], f1[i][0], f2[0][j]);
                f[i][j].resize((r - l + 1 - i - j) / K + 1, -INF64);
                for (int k = 1; k < K; k ++) {
                    if (i + k <= mid - l + 1 && j + K - k <= r - mid) {
                        merge(f3, f1[i][k], f2[K - k][j]);
                        insert(f3, s[mid + K - k]);
                        update(f[i][j], f3);
                    }
                }
            }
        }
    }
}

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        s[i] = s[i - 1] + a[i];
        if (i - K >= 1) s[i] -= a[i - K];
    }
    vector<i64> f[5][5];
    solve(1, N, f);
    for (int i = 1; i * K <= N; i ++) {
        printf("%lld%c", f[0][0][i], (i + 1) * K <= N ? ' ' : '\n');
    }
    return 0;
}