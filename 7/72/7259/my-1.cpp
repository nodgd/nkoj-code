#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int P = 1000000007;

int N, A, B, ans;
char a[MAX_N], b[MAX_N];
int inv[MAX_N], fac[MAX_N], ifac[MAX_N];

int main() {
    scanf("%d%s%s", &N, a + 1, b + 1);
    for (int i = 1; i <= N; i ++) {
        A += a[i] == '1';
        B += b[i] == '1';
    }
    inv[1] = 1;
    fac[0] = fac[1] = 1;
    ifac[0] = ifac[1] = 1;
    for (int i = 2; i <= N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        fac[i] = 1ll * fac[i - 1] * i % P;
        ifac[i] = 1ll * ifac[i - 1] * inv[i] % P;
    }
    for (int i = abs(A - B); i <= min(A + B, N + N - A - B); i += 2) {
        ans = (ans + 1ll * ifac[i] * ifac[N - i]) % P;
    }
    ans = 1ll * ans * fac[N] % P;
    printf("%d\n", ans);
    return 0;
}