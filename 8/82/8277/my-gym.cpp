#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;

int T, N, M;
int a[MAX_N], ac[4], h[MAX_N];
i64 b[MAX_N];

bool check(i64 t) {
    i64 c[4] = {};
    for (int i = 1; i <= 3; i ++) c[i] = t / N * ac[i];
    t %= N;
    for (int i = 1; i <= t; i ++) c[a[i]] ++;
    for (int i = 1; i <= M; i ++) b[i] = h[i];
    for (int i = 1; i <= M && c[3]; i ++) if (b[i] & 1 && b[i] >= 3) b[i] -= 3, c[3] --;
    for (int i = 1; i <= M && c[3] >= 2; i ++) if (b[i] >= 6) t = min(b[i] / 6 * 2, c[3]), b[i] -= t * 3, c[3] -= t;
    if (c[3] >= 2) {
        for (int i = 1; i <= M && c[3]; i ++) if (b[i] == 4) b[i] = 1, c[3] --;
    } else if (c[3] == 1) {
        nth_element(b + 1, b + M, b + M + 1);
        b[M] = max(b[M] - 3, 0ll), c[3] --;
    }
    c[2] += c[3], c[3] = 0;
    for (int i = 1; i <= M && c[2]; i ++) if (b[i] >= 2) t = min(b[i] / 2, c[2]), b[i] -= t * 2, c[2] -= t;
    c[1] += c[2], c[2] = 0;
    for (int i = 1; i <= M; i ++) c[1] -= b[i], b[i] = 0;
    return c[1] >= 0;
}
int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        ac[1] = ac[2] = ac[3] = 0;
        i64 as = 0, l = 0, r = 0, mid;
        for (int i = 1; i <= N; i ++) scanf("%d", &a[i]), ac[a[i]] ++, as += a[i];
        scanf("%d", &M);
        for (int i = 1; i <= M; i ++) scanf("%d", &h[i]), l += h[i];
        r = ((l + M + M - 1) / as + 1) * N, l = l / as * N;
        for (; l < r; check(mid = l + r >> 1) ? r = mid : l = mid + 1);
        printf("%lld\n", l);
    }
    return 0;
}