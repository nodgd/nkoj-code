#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;

const int MAX_N = 500 + 5;
const int P = 1000000007;

int N;
char a[MAX_N][MAX_N];
u32 f[2][MAX_N][MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
        f[0][i][i] = 1;
    }
    for (int i = 1; i <= N - 1; i ++) {
        for (int x1 = 1; x1 <= N - i; x1 ++) {
            char a1 = a[x1][N + 1 - i - x1];
            for (int x2 = i + 1; x2 <= N; x2 ++) {
                char a2 = a[x2][N + 1 + i - x2];
                f[i & 1][x1][x2] = a1 != a2 ? 0 : (
                    f[~i & 1][x1][x2] +
                    f[~i & 1][x1][x2 - 1] +
                    f[~i & 1][x1 + 1][x2] +
                    f[~i & 1][x1 + 1][x2 - 1]
                ) % P;
            }
        }
    }
    printf("%d\n", f[N - 1 & 1][1][N]);
    return 0;
}