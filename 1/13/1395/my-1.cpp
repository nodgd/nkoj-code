#include <cstdio>

using namespace std;

const int MAX_N = 200 + 5;
const int P = 504;

int N, K;
int f[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    f[0][0] = 1;
    for (int i = 1; i <= N * 2 - 1; i ++) {
        int c = i - (i % 2 == 0);
        f[i][0] = 1;
        for (int j = 1; j <= c && j <= K; j ++) {
            f[i][j] = (f[i - 1][j - 1] * (c - j + 1) + f[i - 1][j]) % P;
        }
        // for (int j = 0; j <= c; j ++) {
        //     printf("%d%c", f[i][j], j < c ? ' ' : '\n');
        // }
    }
    printf("%d\n", K <= N * 2 - 1 ? f[N * 2 - 1][K] : 0);
    return 0;
}