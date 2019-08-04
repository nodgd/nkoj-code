#include <cstdio>

using namespace std;

const int MAX_N = 5000 + 5;
const int P = 19930125;

int N;
int f[MAX_N][MAX_N];

int decom(int n, int m) {
    if (m == 1 || n == 0) {
        return f[n][m] = 1;
    } else if (f[n][m] != -1) {
        return f[n][m];
    } else if (n < m) {
        return f[n][m] = decom(n, n);
    } else {
        int t = decom(n - m, m) + decom(n, m - 1);
        return f[n][m] = t < P ? t : t - P;
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 0; i <= N; i ++) {
        for (int j = 0; j <= N; j ++) {
            f[i][j] = -1;
        }
    }
    printf("%d\n", (decom(N, N) - 1 + P) % P);
    return 0;
}