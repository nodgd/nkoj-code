#include <cstdio>

using namespace std;

const int MAX_N = 5000 + 5;
const int P = 1000000007;

int n, f[MAX_N];

int main() {
    scanf("%d", &n);
    f[1] = 1;
    for (int i = 2; i <= n; i ++) {
        for (int j = i; j >= 1; j --) {
            f[j] = (1ll * f[j] * (i - 1) + f[j - 1]) % P;
        }
    }
    int c = 1, ans = 0;
    for (int j = 1; j <= n; j ++) {
        ans = (ans + 1ll * f[j] * c) % P;
        c = 1ll * c * (j <= 2 ? 1 : j) % P;
    }
    printf("%d\n", ans);
    return 0;
}