#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 30 + 5;

int N, M;
int f[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    f[0][0] = 1;
    for (int i = 1; i <= M; i ++) {
        for (int j = 0; j < N; j ++) {
            f[i][j] = f[i - 1][j ? j - 1 : N - 1] + f[i - 1][j + 1 < N ? j + 1 : 0];
        }
    }
    printf("%d\n", f[M][0]);
    return 0;
}