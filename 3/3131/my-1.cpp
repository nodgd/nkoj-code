#include <cstdio>

using namespace std;

const int MAX_N = 35 + 5;

int decom(int n, int m) {
    static int f[MAX_N][MAX_N];
    if (n <= 1 || m == 1) {
        return 1;
    } else if (f[n][m]) {
        return f[n][m];
    } else if (n < m) {
        return f[n][m] = decom(n, n);
    } else {
        return f[n][m] = decom(n - m, m) + decom(n, m - 1);
    }
}

int main() {
    int n;
    scanf("%d", &n);
    printf("%d\n", decom(n, n) - 1);
    return 0;
}