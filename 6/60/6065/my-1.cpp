#include <bits/stdc++.h>

using namespace std;

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_K = 10 + 5;

int N, M, K;
char a[MAX_N], b[MAX_N];
int f[MAX_N][MAX_N];

int main() {
    scanf("%d%d%d", &N, &M, &K);
    scanf("%s%s", a + 1, b + 1);
    for (int k = 1; k <= K; k ++) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (a[i] == b[j]) {
                    f[i][j] = f[i - 1][j - 1] + 1;
                }
            }
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (f[i][j] < f[i - 1][j]) {
                    f[i][j] = f[i - 1][j];
                }
                if (f[i][j] < f[i][j - 1]) {
                    f[i][j] = f[i][j - 1];
                }
            }
        }
    }
    printf("%d\n", f[N][M]);
    return 0;
}