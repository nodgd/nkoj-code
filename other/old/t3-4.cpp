#include <cstdio>
#include <ctime>

using namespace std;

const int MAX_N = 20000 + 5;
const int MAX_M = 200 + 5;
const int P = 1000000007;

int f[MAX_M][MAX_N];

int main() {
    int N;
    //scanf("%d", &N);
    N = 20000;
    f[0][0] = 1;
    for (int i = 1; i * (i + 1) / 2 <= N; i ++) {
        for (int j = i; j <= N; j ++) {
            f[i][j] = (f[i - 1][j - i] + f[i][j - i]) % P;
        }
    }
    int ans = 0;
    for (int i = 1; i * (i + 1) / 2 <= N; i ++) {
        ans = (ans + f[i][N]) % P;
    }
    printf("%d\n", ans);
    printf("time = %d\n", clock());
    return 0;
}