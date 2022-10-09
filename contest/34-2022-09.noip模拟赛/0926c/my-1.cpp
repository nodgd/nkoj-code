#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000 + 5;
const int P = 1000000007;

int N, a[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    int ans = 0, t = 0, s;
    for (int i = 1; i <= a[N]; i ++) {
        s = 1;
        for (int j = 1; j <= N; j ++) {
            s = 1ll * s * min(i, a[j]) % P;
        }
        ans = (ans + 1ll * i * (s - t + P)) % P;
        t = s;
    }
    fprintf(stderr, "ans0=%d\n", ans);
    t = 1;
    for (int j = 1; j <= N; j ++) {
        t = 1ll * t * a[j] % P;
    }
    ans = 1ll * ans * power_mod(t, P - 2) % P;
    printf("%d\n", ans);
    return 0;
}