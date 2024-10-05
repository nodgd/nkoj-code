#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;

const int MAX_N = 100000 + 5;
const i64 P = 1000000000000000003ll, B = 37;

int N;
i64 ans;
char s[MAX_N];
i64 ha[MAX_N], pw[MAX_N];
int g[MAX_N], n;
i64 val[MAX_N];

int main() {
    scanf("%s", s + 1);
    N = strlen(s + 1);
    pw[0] = 1 - P;
    for (int i = 1; i <= N; i ++) {
        ha[i] = ((i128)ha[i - 1] * B + (s[i] - 'a')) % P;
        pw[i] = (i128)pw[i - 1] * B % P;
    }
    ans = 1;
    for (int len = 1; len < N; len ++) {
        for (int i = 0; i < len; i ++) {
            g[i] = __gcd(len, i) == 1;
        }
        n = 0;
        for (int r = len + 1; r <= N; r ++) {
            if (!g[r % len]) continue;
            val[n ++] = (ha[r] - (i128)ha[r - len - 1] * pw[len + 1]) % P;
        }
        sort(val, val + n);
        n = unique(val, val + n) - val;
        if (len % 2000 == 0) fprintf(stderr, "  len=%d, n=%d\n", len, n);
        ans += 1ll * n * (len + 1);
    }
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}