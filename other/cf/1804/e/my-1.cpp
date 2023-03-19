#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 20 + 5;
const int MAX_2N = 1 << 20 | 5;

int N, M;
int e[MAX_N];
int f[MAX_2N], g[MAX_2N];
int go[MAX_N];

void run_output(int s, int x, int u) {
    int la = u;
    while (1) {
        go[x] = la + 1;
        la = x;
        if (x == u) break;
        int ss = s ^ 1 << x;
        for (int y = 0; y < N; y ++) {
            if ((f[ss] >> y & 1) && (e[x] >> y & 1)) {
                s = ss, x = y;
                break;
            }
        }
    }
    printf("Yes\n");
    for (int i = 0; i < N; i ++) {
        int t = go[i];
        if (!t) {
            for (int j = 0; j < N; j ++) {
                if (go[j] && (e[i] >> j & 1)) {
                    t = j + 1;
                    break;
                }
            }
        }
        printf("%d%c", t, i + 1 < N ? ' ' : '\n');
    }
    exit(0);
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        x --, y --;
        e[x] |= 1 << y;
        e[y] |= 1 << x;
    }

    for (int s = 1, x = 0; s < 1 << N; s ++) {
        if (s >> x + 1 & 1) x ++;
        g[s] = g[s ^ 1 << x] | e[x] | 1 << x;
    }
    int sn = (1 << N) - 1;
    for (int u = 0; u < N; u ++) {
        f[1 << u] = 1 << u;
        for (int s = 1 << u; s < 1 << N; s += 1 << u) {
            for (int x = u; x < N; x ++) {
                if ((s >> x & 1) && (f[s] >> x & 1)) {
                    if ((e[u] >> x & 1) && (g[s] == sn)) {
                        run_output(s, x, u);
                    }
                    for (int y = u; y < N; y ++) {
                        if ((~s >> y & 1) && (e[x] >> y & 1)) {
                            f[s | 1 << y] |= 1 << y;
                        }
                    }
                }
            }
        }
        for (int s = 0; s < 1 << N; s ++) {
            f[s] = 0;
        }
    }
    printf("No\n");
    return 0;
}