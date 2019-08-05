#include <cstdio>

using namespace std;

const int MAX_N = 5000 + 5;
const int P = 1000000007;

int n;
int f[MAX_N];

int main() {
    scanf("%d", &n);
    f[1] = 1;
    for (int i = 2; i <= n; i ++) {
        for (int j = i; j >= 1; j --) {
            f[j] =  (1ll * f[j] * j + f[j - 1]) % P;
        }
    }
    int ans = 0;
    for (int j = 1; j <= n; j ++) {
        ans += f[j];
        ans -= ans >= P ? P : 0;
    }
    printf("%d\n", ans);
    return 0;
}