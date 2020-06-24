#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000000 + 5;

int N, K;
char a[MAX_N];
int b[128], b_, ans;
unsigned f[1 << 19 | 5];

int main() {
    scanf("%d%d", &N, &K);
    scanf("%s", a);
    for (int i = 0, x = 0; a[i]; i ++) {
        b[a[i]] = b[a[i]] ? b[a[i]] : ++ b_;
        x = x << 3 | b[a[i]] - 1;
        if (i >= N) {
            x -= b[a[i - N]] - 1 << N * 3;
        }
        if (i + 1 >= N && (~f[x >> 5] >> (x & 31) & 1)) {
            ans ++;
            f[x >> 5] |= 1u << (x & 31);
        }
    }
    printf("%d\n", ans);
    return 0;
}