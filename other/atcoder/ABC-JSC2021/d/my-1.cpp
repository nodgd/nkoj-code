#include <bits/stdc++.h>

using namespace std;

const int P = 1000000007;

int power_mod(int a, int b) {
    int c = 1; 
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    int N, M, ans;
    scanf("%d%d", &N, &M);
    ans = (M - 1ll) * power_mod(M - 2, N - 1) % P;
    printf("%d\n", ans);
    return 0;
}