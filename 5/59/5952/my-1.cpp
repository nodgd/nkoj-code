#include <cstdio>

using namespace std;

const int MAX_N = 200000 + 5;
const int P = 1000000007;

int N;
int a[MAX_N], s[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        s[i] = s[i - 1] + a[i];
        s[i] -= s[i] >= P ? P : 0;
    }
    int ans = 0, u = 0, v = 0;
    for (int i = 1; i <= N; i ++) {
        ans += 1ll * s[i] * s[i] % P * i % P;
        ans -= ans >= P ? P : 0;
        ans -= 2ll * s[i] * u % P;
        ans += ans < 0 ? P : 0;
        ans += v;
        ans -= ans >= P ? P : 0;
        u += s[i];
        u -= u >= P ? P : 0;
        v += 1ll * s[i] * s[i] % P;
        v -= v >= P ? P : 0;
    }
    printf("%d\n", ans);
    return 0;
}