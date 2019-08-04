#include <cstdio>
#include <ctime>

using namespace std;

const int MAX_N = 20000 + 5;
const int MAX_M = 200 + 5;
const int P = 1000000007;

int N;

//把n拆成m个数
int dec(int n, int m) {
    static int f[MAX_N][MAX_M];
    int x = m * (m + 1) / 2;
    if (n < x || m == 0) {
        return 0;
    } else if (n == x || m == 1) {
        return 1;
    } else if (f[n][m]) {
        return f[n][m];
    } else {
        int t = dec(n - m, m - 1) + dec(n - m, m);
        return f[n][m] = t < P ? t : t - P;
    }
}

int main() {
    //scanf("%d", &N);
    N = 20000;
    int ans = 0;
    for (int m = 1; m * (m + 1) / 2 <= N ; m ++) {
        ans += dec(N, m);
        ans -= ans >= P ? P : 0;
    }
    printf("%d\n", ans);
    printf("time = %d\n", clock());
    return 0;
}