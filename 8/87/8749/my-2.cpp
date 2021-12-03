#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int P = 998244353;

int N, f, inv[MAX_N];

int main() {
    scanf("%d", &N);
    if (N == 0) printf("0\n"), exit(0);
    inv[1] = f = 1;
    for (int i = 2; i <= N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        f = (f + 3ll + 2 * (P - inv[i])) % P;
    }
    printf("%u\n", f);
    return 0;
}