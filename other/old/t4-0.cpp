#include <cstdio>

using namespace std;

const int MAX_N = 5000 + 5;

int F(int n) {
    static int f[MAX_N] = {1, 1};
    if (!f[n]) {
        for (int k = 0, c = 1; k <= n - 1; k ++) {
            f[n] += c * F(n - 1 - k);
            c = c * (n - 1 - k) / (k + 1);
        }
    }
    return f[n];
}

int main() {
    int n;
    scanf("%d", &n);
    printf("%d\n", F(n));
    return 0;
}