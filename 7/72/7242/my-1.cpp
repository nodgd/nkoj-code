#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 50 + 5;
const int MAX_M = 501 + 5;
const int MAX_K = 200 + 5;
const int MAX_MAT = 250 + 5;
const i64 INF64 = 1e18;
typedef i64 Matrix[MAX_MAT][MAX_MAT];

int N, M, K, T, W, F;
int vc[MAX_N];
struct Tuple {
    int x, y, t;
    bool operator < (const Tuple &b) const {
        return t < b.t;
    }
} e[MAX_M], ev[MAX_K];

Matrix f[32], g;

void mul(Matrix &c, Matrix &a, Matrix &b, int n, int d, int m) {
    static Matrix t;
    for (int i = 0; i < n; i ++) {
        for (int k = 0; k < m; k ++) {
            t[i][k] = -INF64;
        }
    }
    int m4 = m - (m & 3);
    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < d; j ++) {
            i64 aij = a[i][j], *bj = b[j], *ti = t[i];
            for (int k = 0; k < m4; k += 4) {
                ti[k    ] = max(ti[k    ], aij + bj[k    ]);
                ti[k + 1] = max(ti[k + 1], aij + bj[k + 1]);
                ti[k + 2] = max(ti[k + 2], aij + bj[k + 2]);
                ti[k + 3] = max(ti[k + 3], aij + bj[k + 3]);
            }
            for (int k = m4; k < m; k ++) {
                t[i][k] = max(t[i][k], a[i][j] + b[j][k]);
            }
        }
    }
    for (int i = 0; i < n; i ++) {
        for (int k = 0; k < m; k ++) {
            c[i][k] = t[i][k];
        }
    }
}
void init_matrix() {
    F = N * W;
    for (int i = 0; i < F; i ++) {
        for (int j = 0; j < F; j ++) {
            f[0][i][j] = -INF64;
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 1; j < W; j ++) {
            f[0][i * W + j - 1][i * W + j] = 0;
        }
    }
    for (int i = 0; i < M; i ++) {
        f[0][e[i].x * W + e[i].t - 1][e[i].y * W] = vc[e[i].y];
    }
    for (int i = 1; 1 << i <= T; i ++) {
        mul(f[i], f[i - 1], f[i - 1], F, F, F);
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < W; j ++) {
            g[0][i * W + j] = -INF64;
        }
    }
    g[0][0] = vc[0];
}

int main() {
    scanf("%d%d%d%d", &N, &M, &T, &K);
    for (int i = 0; i < N; i ++) {
        scanf("%d", &vc[i]);
    }
    for (int i = 0; i < M; i ++) {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].t);
        e[i].x --, e[i].y --;
        W = max(W, e[i].t);
    }
    for (int i = 0; i < K; i ++) {
        scanf("%d%d%d", &ev[i].t, &ev[i].x, &ev[i].y);
        ev[i].x --;
    }
    init_matrix();
    sort(ev, ev + K);
    ev[K].t = T;
    for (int i = 0, now = 0; i <= K; i ++) {
        for (int j = 29; j >= 0; j --) {
            if (now + (1 << j) <= ev[i].t) {
                now += 1 << j;
                mul(g, g, f[j], 1, F, F);
            }
        }
        g[0][ev[i].x * W] += ev[i].y;
    }
    printf("%lld\n", g[0][0] < 0 ? -1 : g[0][0]);
    return 0;
}