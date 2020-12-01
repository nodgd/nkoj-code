#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;
const int P = 1000000007;

int N, M;
int a[MAX_N];
int f[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            f[i][j] = a[i] < a[j];
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x, y, t;
        scanf("%d%d", &x, &y);
        t = f[x][y] + f[y][x];
        t = t & 1 ? t < P ? t + P >> 1 : t - P >> 1 : t >> 1;
        f[x][y] = f[y][x] = t;
        for (int j = 1; j <= N; j ++) {
            if (j != x && j != y) {
                t = f[x][j] + f[y][j];
                t = t & 1 ? t < P ? t + P >> 1 : t - P >> 1 : t >> 1;
                f[x][j] = f[y][j] = t;
            }
        }
        for (int j = 1; j <= N; j ++) {
            if (j != x && j != y) {
                t = f[j][x] + f[j][y];
                t = t & 1 ? t < P ? t + P >> 1 : t - P >> 1 : t >> 1;
                f[j][x] = f[j][y] = t;
            }
        }
    }
    long long t = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j < i; j ++) {
            t += f[i][j];
        }
    }
    int ans = t % P;
    for (int i = 1; i <= M; i ++) {
        ans <<= 1, ans -= ans >= P ? P : 0;
    }
    printf("%d\n", ans);
    return 0;
}