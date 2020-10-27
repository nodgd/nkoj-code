#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000 + 5;
const int MAX_M = 1000 + 5;
const int INF32 = 1e9;

int N, M;
char a[MAX_N], b[MAX_N];
int f[MAX_M], go[MAX_M][26], g[2][MAX_M];

int main() {
    scanf("%s%s", a + 1, b + 1);
    N = strlen(a + 1);
    M = strlen(b + 1);
    f[1] = 0;
    for (int i = 2, j = 0; i <= M; i ++) {
        for (; j && b[i] != b[j + 1]; j = f[j]);
        f[i] = j += a[i] == b[j + 1];
    }
    for (int i = 0; i < M; i ++) {
        for (int c = 'a'; c <= 'z'; c ++) {
            int j = i;
            for (; j && b[j + 1] != c; j = f[j]);
            go[i][c - 'a'] = j += b[j + 1] == c;;
        }
    }
    g[0][0] = 0;
    for (int j = 1; j < M; j ++) {
        g[0][j] = INF32;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < M; j ++) {
            g[i & 1][j] = g[~i & 1][j] + 1;
        }
        for (int j = 0; j < M; j ++) {
            int jj = go[j][a[i] - 'a'];
            g[i & 1][jj] = min(g[i & 1][jj], g[~i & 1][j]);
        }
    }
    int ans = INF32;
    for (int j = 0; j < M; j ++) {
        ans = min(ans, g[N & 1][j]);
    }
    printf("%d\n", ans);
    return 0;
}