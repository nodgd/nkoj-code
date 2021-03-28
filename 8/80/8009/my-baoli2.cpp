#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q;
int a[MAX_N], b[MAX_N];

int main() {
    scanf("%d%d", &N, &Q);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i], &b[i]);
    }
    for (; Q --; ) {
        register int l, r, c, d;
        scanf("%d%d%d%d", &l, &r, &c, &d);
        register int *ai = a + l, *bi = b + l, ans = 0;
        for (; l + 7 <= r; l += 8, ai += 8, bi += 8) {
            ans += (ai[0] ^ c) <= (bi[0] <= d ? bi[0] : d);
            ans += (ai[1] ^ c) <= (bi[1] <= d ? bi[1] : d);
            ans += (ai[2] ^ c) <= (bi[2] <= d ? bi[2] : d);
            ans += (ai[3] ^ c) <= (bi[3] <= d ? bi[3] : d);
            ans += (ai[4] ^ c) <= (bi[4] <= d ? bi[4] : d);
            ans += (ai[5] ^ c) <= (bi[5] <= d ? bi[5] : d);
            ans += (ai[6] ^ c) <= (bi[6] <= d ? bi[6] : d);
            ans += (ai[7] ^ c) <= (bi[7] <= d ? bi[7] : d);
        }
        for (; l <= r; l ++) {
            ans += (a[l] ^ c) <= (b[l] <= d ? b[l] : d);
        }
        printf("%d\n", ans);
    }
    return 0;
}