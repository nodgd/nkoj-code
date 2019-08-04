#include <cstdio>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 500 + 5;
const int P = 1000000007;

int f[2][MAX_N];

int main() {
    int N, ans = 0;
    scanf("%d", &N);
    f[0][0] = 1;
    for (int i = 1; i * (i + 1) / 2 <= N; i ++) {
        int ii = i % 2;
        for (int j = 0; j < i; j ++) {
            f[ii][j] = 0;
        }
        for (int j = i; j <= N; j ++) {
            f[ii][j] = (f[1 - ii][j - i] + f[ii][j - i]) % P;
        }
        ans = (ans + f[ii][N]) % P;
    }
    printf("%d\n", ans);
    return 0;
}