#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_M = 10 + 5;
const int MAX_2M = 1 << 10 | 5;
const int INF = 999999999;

int N, M, MM;
char a[MAX_N][MAX_M];
int obs[MAX_N];
int f[2][MAX_2M][MAX_2M];
int c[MAX_2M];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i]);
        for (int j = 0; j < M; j ++) {
            if (a[i][j] == '#') {
                obs[i] |= 1 << j;
            }
        }
    }
    MM = (1 << M) - 1;
    for (int S = 1; S <= MM; S ++) {
        c[S] = c[S >> 1] + (S & 1);
    }
    for (int i = 0; i < 2; i ++) {
        for (int S1 = 0; S1 <= MM; S1 ++) {
            for (int S2 = 0; S2 <= MM; S2 ++) {
                f[i][S1][S2] = -INF;
            }
        }
    }
    f[2 & 1][obs[2]][obs[1]] = 0;
    for (int i = 3; i <= N; i ++) {
        for (int S1 = 0; S1 <= MM; S1 ++) {
            for (int S2 = 0; S2 <= MM; S2 ++) {
                if (f[~i & 1][S1][S2] < 0) {
                    continue;
                }
                int F = 0;
                for (int j = 1; j < M - 1; j ++) {
                    if (!(S1 >> j - 1 & 7 || S2 >> j & 1 || obs[i] >> j & 1)) {
                        F |= 1 << j;
                    }
                }
                int G = 0;
                do {
                    if ((G & G << 1) == 0 && (G & G << 2) == 0) {
                        int SS1 = obs[i] | G;
                        int SS2 = S1 | G | G << 1 | G >> 1;
                        if (f[i & 1][SS1][SS2] < f[~i & 1][S1][S2] + c[G]) {
                            f[i & 1][SS1][SS2] = f[~i & 1][S1][S2] + c[G];
                        }
                    }
                } while (G = G - 1 & F);
                f[~i & 1][S1][S2] = -INF;
            }
        }
    }
    int ans = 0;
    for (int S1 = 0; S1 <= MM; S1 ++) {
        for (int S2 = 0; S2 <= MM; S2 ++) {
            if (ans < f[N & 1][S1][S2]) {
                ans = f[N & 1][S1][S2];
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}