#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 7 + 5;
const int MAX_2N = 1 << 7 | 5;
const int MAX_N2 = 64 | 5;
const int INF32 = 1e9;

int T, N;
int A, C, Mx, My, Sx, Sy;
char Ty[5];

int ax[MAX_N], ay[MAX_N];
int n, nx, sx[MAX_N], ny, sy[MAX_N];
int f[MAX_2N][MAX_N2];
int q[MAX_N2], qhead, qtail, inq[MAX_N2];

void create_data() {
    const int B = 0xffff;
    for (int i = 0; i < N; i ++) {
        ax[i] = Sx % Mx, ay[i] = Sy % My;
        if (Ty[0] == 'B' && i < 3) {
            ax[i] += Mx, ay[i] += My;
        }
        Sx = 1ll * Sx * A + C >> 16 & B;
        Sy = 1ll * Sy * A + C >> 16 & B;
    }
}
inline void umin(int &u, int v) {
    u = u > v ? v : u;
}
void solve() {
    for (int i = 0; i < N; i ++) {
        // printf("(%d,%d)%c", ax[i], ay[i], i + 1 < N ? ' ' : '\n');
        sx[i] = ax[i], sy[i] = ay[i];
    }
    sort(sx, sx + N);
    nx = unique(sx, sx + N) - sx;
    for (int i = 0; i < N; i ++) {
        ax[i] = lower_bound(sx, sx + nx, ax[i]) - sx;
    }
    sort(sy, sy + N);
    ny = unique(sy, sy + N) - sy;
    for (int i = 0; i < N; i ++) {
        ay[i] = lower_bound(sy, sy + ny, ay[i]) - sy;
    }
    n = 64;
    for (int s = 1; s < 1 << N; s ++) {
        for (int i = 0; i < n; i ++) {
            f[s][i] = INF32;
        }
    }
    for (int i = 0; i < N; i ++) {
        f[1 << i][ax[i] << 3 | ay[i]] = 0;
    }
    for (int s = 1; s < 1 << N; s ++) {
        int *fs = f[s];
        for (int t = s - 1 & s; t << 1 >= s; t = t - 1 & s) {
            int *ft0 = f[t], *ft1 = f[s - t];
            for (int i = 0; i < n; i ++) {
                umin(fs[i], ft0[i] + ft1[i]);
            }
        }
        qhead = qtail = 0;
        for (int x = 0; x < nx; x ++) {
            for (int y = 0; y < ny; y ++) {
                int i = x << 3 | y;
                q[qtail ++] = i, inq[i] = 1;
            }
        }
        sort(q, q + qtail, [&] (int i, int j) {
            return f[s][i] < f[s][j];
        });
        while (qhead != qtail) {
            int i = q[qhead];
            qhead = qhead + 1 & 63;
            inq[i] = 0;
            int x = i >> 3, y = i & 7;
            static auto update = [&] (int j, int tf) {
                if (fs[j] > tf) {
                    fs[j] = tf;
                    if (!inq[j]) {
                        inq[j] = 1;
                        q[qtail] = j;
                        qtail = qtail + 1 & 63;
                    }
                }
            };
            if (x > 0) update(i - 8, fs[i] + sx[x] - sx[x - 1]);
            if (y > 0) update(i - 1, fs[i] + sy[y] - sy[y - 1]);
            if (x + 1 < nx) update(i + 8, fs[i] + sx[x + 1] - sx[x]);
            if (y + 1 < ny) update(i + 1, fs[i] + sy[y + 1] - sy[y]);
        }
    }
    int res = INF32, s = (1 << N) - 1;
    for (int i = 0; i < n; i ++) {
        umin(res, f[s][i]);
    }
    printf("%d\n", res);
}

int main() {
    scanf("%d%d", &T, &N);
    scanf("%d%d%d%d%d%d%s", &A, &C, &Mx, &My, &Sx, &Sy, Ty);
    for (int i = 0; i < T; i ++) {
        // printf("Case %d:\n", i);
        create_data();
        solve();
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}