#include <cstdio>
#include <ctime>

using namespace std;

const int MAX_N = 20000 + 5;
const int P = 1000000007;

int N;

//把n拆成最大不超过m
int dec(int n, int m) {
    static int f[MAX_N][MAX_N];
    int x = m * (m + 1) / 2;
    if (x < n) {
        return 0;
    } else if (n == 0 || n == 1) {
        return 1;
    } else if (f[n][m]) {
        return f[n][m];
    } else if (n < m) {
        return f[n][m] = dec(n, n);
    } else {
        int t = dec(n - m, m - 1) + dec(n, m - 1);
        return f[n][m] = t < P ? t : t - P;
    }
}

int main() {
    //scanf("%d", &N);
    N = 20000;
    printf("%d\n", dec(N, N));
    printf("time = %d\n", clock());
    return 0;
}