#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 18 + 5;
const int MAX_2N = 1 << 18 | 5;
const int INF32 = 1e9;

int N, ans, a[MAX_N][2];
int bc[MAX_2N], f[MAX_2N][MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%d", &a[i][0]);
    }
    for (int i = 0; i < N; i ++) {
        scanf("%d", &a[i][1]);
    }
    for (int s = 1; s < 1 << N; s ++) {
        bc[s] = bc[s >> 1] + (s & 1);
        int c = bc[s] - 1;
        for (int i = 0; i < N; i ++) {
            int *fs = f[s], *fsi = f[s ^ 1 << i];
            fs[i] = INF32;
            if (s == 1 << i) {
                fs[i] = 0;
            } else if (s >> i & 1) {
                fs[i] = INF32;
                int ai = a[i][i - c & 1];
                for (int j = 0; j < N; j ++) {
                    if (j != i && (s >> j & 1) && a[j][j - (c - 1) & 1] <= ai) {
                        fs[i] = min(fs[i], fsi[j]);
                    }
                }
                fs[i] += bc[s >> i + 1];
            }
        }
    }
    ans = INF32;
    for (int i = 0; i < N; i ++) {
        ans = min(ans, f[(1 << N) - 1][i]);
    }
    printf("%d\n", ans >= INF32 ? -1 : ans);
    return 0;
}