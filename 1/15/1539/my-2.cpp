#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 50000 + 5;

int N, n, c[MAX_N];
i64 b[MAX_N], f[MAX_N];
struct Square {
    int x, y;
    bool operator < (const Square &t) const {
        return y > t.y || y == t.y && x > t.x;
    }
} a[MAX_N];

int check_slope(int i, int j, i64 k) {
    i64 t = (b[j] - b[i]) * k - (f[j] - f[i]);
    return t > 0 ? 1 : t < 0 ? -1 : 0;
}
int check_cross(int i, int j, int k) {
    i64 t = (b[j] - b[i]) * (f[k] - f[i]) - (b[k] - b[i]) * (f[j] - f[i]);
    return t > 0 ? 1 : t < 0 ? -1 : 0;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i].x, &a[i].y);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1, x = 0; i <= N; i ++) {
        if (a[i].x > x) {
            a[++ n] = a[i];
            x = a[i].x;
        }
    }
    N = n;
    c[n = 1] = 0;
    b[0] = -a[1].y;
    for (int i = 1, k = 1; i <= N; i ++) {
        for (; k < n && check_slope(c[k], c[k + 1], a[i].x) > 0; k ++);
        int j = c[k];
        f[i] = f[j] - 1ll * a[i].x * b[j];
        b[i] = -a[i + 1].y;
        // printf("k=%d, n=%d, i=%d, j=%d, (%lld,%lld)\n", k, n, i, j, b[i], f[i]);
        for (; k < n && check_cross(c[n - 1], c[n], i) < 0; n --);
        c[++ n] = i;
    }
    printf("%lld\n", f[N]);
    return 0;
}