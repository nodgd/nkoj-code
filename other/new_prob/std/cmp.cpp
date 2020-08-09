#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int P = 1000000007;

int N, a[MAX_N], b[MAX_N], c[MAX_N];
int fac[MAX_N], op, rk_a, rk_b;

int main() {
    freopen("cmp.in", "r", stdin);
    freopen("cmp.out", "w", stdout);
    scanf("%d", &N);
    for (int i = fac[0] = 1; i <= N; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        int t = a[i] - 1;
        for (int j = a[i]; j >= 1; j -= j & -j) {
            t -= c[j];
        }
        for (int j = a[i]; j <= N; j += j & -j) {
            c[j] ++;
        }
        rk_a = (rk_a + 1ll * fac[N - i] * t) % P;
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &b[i]);
        if (!op && a[i] != b[i]) {
            op = a[i] < b[i] ? -1 : 1;
        }
        for (int j = b[i]; j <= N; j += j & -j) {
            c[j] --;
        }
        int t = 0;
        for (int j = b[i]; j >= 1; j -= j & -j) {
            t += c[j];
        }
        rk_b = (rk_b + 1ll * fac[N - i] * t) % P;
    }
    if (op == 0) {
        printf("=\n0\n");
    } else if (op == -1) {
        printf("<\n%d\n", (rk_b - rk_a + P) % P);
    } else {
        printf(">\n%d\n", (rk_a - rk_b + P) % P);
    }
    return 0;
}