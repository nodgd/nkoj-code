#include <bits/stdc++.h>

using namespace std;

typedef pair<int,int> p32;

const int MAX_N = 200000 + 5;
const int P0 = 479 << 21 | 1;
const int P1 = 119 << 23 | 1;
const int B0 = 37;
const int B1 = 31;

int N, M, n;
char s[MAX_N];
p32 a[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    scanf("%s", s + 1);
    int bm0 = 1, bm1 = 1;
    for (int i = 1; i <= M; i ++) {
        bm0 = 1ll * bm0 * B0 % P0;
        bm1 = 1ll * bm1 * B1 % P1;
    }
    int x0 = 0, x1 = 0;
    for (int i = 1; i <= N; i ++) {
        x0 = (1ll * x0 * B0 + (s[i] - 'a' + 1)) % P0;
        x1 = (1ll * x1 * B1 + (s[i] - 'a' + 1)) % P1;
        if (i > M) {
            x0 -= (s[i - M] - 'a' + 1ll) * bm0 % P0;
            x0 += x0 < 0 ? P0 : 0;
            x1 -= (s[i - M] - 'a' + 1ll) * bm1 % P1;
            x1 += x1 < 0 ? P1 : 0;
        }
        if (i >= M) {
            a[++ n] = make_pair(x0, x1);
        }
    }
    sort(a + 1, a + 1 + n);
    n = unique(a + 1, a + 1 + n) - a - 1;
    printf("%d\n", n);
    return 0;
}