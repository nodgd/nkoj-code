#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200 + 5;
const i64 INF64 = 999999999999999999ll;

int N, ax[MAX_N], ay[MAX_N];
i64 m[MAX_N][MAX_N];
int n0, n1, lin[2][MAX_N], vis[2][MAX_N], vis_;
i64 lev[2][MAX_N], slack[MAX_N], ans;

bool km_hungary(int i) {
    vis[0][i] = vis_;
    for (int j = 1; j <= n1; j ++) {
        if (vis[1][j] != vis_) {
            i64 d = lev[0][i] + lev[1][j] - m[i][j];
            if (d == 0) {
                vis[1][j] = vis_;
                if (!lin[1][j] || km_hungary(lin[1][j])) {
                    lin[1][j] = i;
                    lin[0][i] = j;
                    return true;
                }
            } else if (d > 0) {
                slack[j] = slack[j] > d ? d : slack[j];
            }
        }
    }
    return false;
}

i64 km() {
    for (int j = 1; j <= n1; j ++) {
        lin[1][j] = 0;
        lev[1][j] = 0;
    }
    for (int i = 1; i <= n0; i ++) {
        lin[0][i] = 0;
        i64 t = 0;
        for (int j = 1; j <= n1; j ++) {
            t = t < m[i][j] ? m[i][j] : t;
        }
        lev[0][i] = t;
    }
    for (int k = 1; k <= n0; k ++) {
        for (int j = 1; j <= n1; j ++) {
            slack[j] = INF64;
        }
        while (true) {
            vis_ ++;
            if (km_hungary(k)) {
                break;
            }
            i64 d = INF64;
            for (int j = 1; j <= n1; j ++) {
                if (vis[1][j] != vis_) {
                    d = d > slack[j] ? slack[j] : d;
                }
            }
            for (int i = 1; i <= n0; i ++) {
                if (vis[0][i] == vis_) {
                    lev[0][i] -= d;
                }
            }
            for (int j = 1; j <= n1; j ++) {
                if (vis[1][j] == vis_) {
                    lev[1][j] += d;
                } else {
                    slack[j] -= d;
                }
            }
        }
    }
    i64 res = 0;
    for (int i = 1; i <= n0; i ++) {
        res += m[i][lin[0][i]];
    }
    return res;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &ax[i], &ay[i]);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            i64 t = 1ll * (ax[i] - ax[j]) * (ay[i] - ay[j]);
            m[i][j] = t > 0 ? t : 0;
        }
    }
    n0 = n1 = N;
    i64 ans = km();
    printf("%lld\n", ans >> 1);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}