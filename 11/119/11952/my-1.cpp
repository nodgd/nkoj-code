#include <bits/stdc++.h>

using namespace std;

const int MAX_P = 20 + 5;
const int MAX_A = 60 + 5;
const int INF32 = 1e9;

int A, B, P;
int f[MAX_P][MAX_A][MAX_A][2];
int g[MAX_P][MAX_A];

int main() {
    scanf("%d%d%d", &A, &B, &P);
    for (int i = 1; i <= P; i ++) {
        int ta, tb, ka, kb;
        scanf("%d%d%d%d", &ta, &tb, &ka, &kb);
        for (int a = 0; a <= A; a ++) {
            for (int b = 0; b <= B; b ++) {
                if (a + b == 0) continue;
                f[i][a][b][0] = INF32;
                f[i][a][b][1] = INF32;
                for (int x = 1; x <= a; x ++) {
                    f[i][a][b][0] = min(f[i][a][b][0], f[i][a - x][b][1] + ta + ka * x * x);
                }
                for (int y = 1; y <= b; y ++) {
                    f[i][a][b][1] = min(f[i][a][b][1], f[i][a][b - y][0] + tb + kb * y * y);
                }
                // printf("f[%d][%d][%d]=%d,%d\n", i, a, b, f[i][a][b][0], f[i][a][b][1]);
            }
        }
        // printf("\n");
    }
    int l = 0, r = INF32;
    while (l < r) {
        int mid = l + r >> 1;
        for (int a = 0; a <= A; a ++) {
            g[0][a] = -INF32;
        }
        g[0][0] = 0;
        for (int i = 1; i <= P; i ++) {
            for (int a = 0, b; a <= A; a ++) {
                g[i][a] = g[i - 1][a];
            }
            for (int x = 0; x <= A; x ++) {
                int y = B;
                for (; y >= 0 && f[i][x][y][0] > mid && f[i][x][y][1] > mid; y --);
                // printf("i=%d,x=%d,y=%d\n", i, x, y);
                if (y >= 0) {
                    for (int a = 0; a <= A; a ++) {
                        g[i][a] = max(g[i][a], g[i - 1][a - x] + y);
                    }
                }
            }
            // for (int a = 0; a <= A; a ++) {
            //     printf("g[%d][%d]=%d\n", i, a, g[i][a]);
            // }
        }
        // printf("mid=%d g[P][A]=%d\n", mid, g[P][A]);
        if (g[P][A] >= B) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%d\n", l);
    return 0;
}