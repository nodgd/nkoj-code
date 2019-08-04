#include <cstdio>

using namespace std;

const int MAX_N = 5000 + 5;
const int P = 19930125;

int N;
int f[MAX_N][MAX_N];

int main() {
    scanf("%d", &N);
    f[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < i; j ++) {
            f[i][j] = f[i - 1][j];
        }
        for (int j = i; j <= N; j ++) {
            int t = f[i][j - i] + f[i - 1][j];
            f[i][j] = t < P ? t : t - P;
        }
    }
    printf("%d\n", (f[N][N] - 1 + P) % P);
    return 0;
}