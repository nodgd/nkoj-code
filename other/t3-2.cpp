#include <cstdio>
#include <ctime>

using namespace std;

const int MAX_N = 20000 + 5;
const int P = 1000000007;

int f[MAX_N][MAX_N];

int main() {
    int N;
    //scanf("%d", &N);
    N = 20000;
    f[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < i; j ++) {
            f[i][j] = f[i - 1][j];
        }
        for (int j = i; j <= N; j ++) {
            f[i][j] = (f[i - 1][j - i] + f[i - 1][j]) % P;
        }
    }
    printf("%d\n", f[N][N]);
    printf("time = %d\n", clock());
    return 0;
}