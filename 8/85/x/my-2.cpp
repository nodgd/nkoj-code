#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 40 + 5;
const int MAX_2N = 1 << 20 | 5;
const int P = 1000003;

struct Point {
    int x, y;
};
inline bool operator == (const Point &a, const Point &b) {
    return a.x == b.x && a.y == b.y;
}
inline bool operator < (const Point &a, const Point &b) {
    return a.x < b.x || a.x == b.x && a.y < b.y;
}
inline Point operator + (const Point &a, const Point &b) {
    return (Point) {a.x + b.x, a.y + b.y};
}
inline Point operator - (const Point &a, const Point &b) {
    return (Point) {a.x - b.x, a.y - b.y};
}
inline i64 operator * (const Point &a, const Point &b) {
    return a.x * b.y - a.y * b.x;
}

int N, n1, n2;
Point p[MAX_N], a[MAX_N], b[MAX_N];
Point f[MAX_2N], g[MAX_2N], h[MAX_2N];
i64 fs[MAX_2N], gs[MAX_2N], hs[MAX_2N];
int hlast[MAX_2N], hnext[MAX_2N], hn;
i64 ans;

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%d%d", &p[i].x, &p[i].y);
    }
    p[N] = p[0];
    for (int i = 0; i < N; i ++) {
        ans += p[i] * p[i + 1];
    }
    n1 = N >> 1, n2 = N - n1;
    for (int i = 0; i < n1; i ++) {
        a[i] = p[i + 1] - p[i];
        Point pp = p[i + 1];
        for (int s = 0, i2 = 1 << i; s < i2; s ++) {
            f[s + i2] = f[s] + a[i];
            fs[s + i2] = fs[s] + f[s] * a[i];
            fs[s] += (pp - f[s]) * a[i];
        }
    }
    for (int s = 0; s < 1 << n1; s ++) {
        printf("s=%d,  f=(%d,%d) fs=%lld\n", s, f[s].x, f[s].y, fs[s]);
        int z = ((i64)f[s].x << 32 ^ f[s].y) % P, j;
        for (j = hlast[z]; j; j = hnext[j]) {
            if (h[j].x == f[s].x && h[j].y == f[s].y) {
                break;
            }
        }
        if (!j) {
            hlast[z] = j = ++ hn;
            h[j] = f[s], hs[j] = fs[s];
        }
        hs[j] = min(hs[j], fs[s]);
    }
    for (int i = 0; i < n2; i ++) {
        b[i] = p[N - i - 1] - p[N - i];
        Point pp = p[N - i - 1];
        for (int s = 0, i2 = 1 << i; s < i2; s ++) {
            g[s + i2] = g[s] + b[i];
            gs[s + i2] = gs[s] + b[i] * g[s];
            gs[s] += b[i] * (pp - g[s]);
        }
    }
    for (int s = 0; s < 1 << n2; s ++) {
        printf("s=%d,  g=(%d,%d) gs=%lld\n", s, g[s].x, g[s].y, gs[s]);
        int z = ((i64)g[s].x << 32 ^ g[s].y) % P, j;
        for (j = hlast[z]; j; j = hnext[j]) {
            if (h[j].x == g[s].x && h[j].y == g[s].y) {
                break;
            }
        }
        if (j) ans = min(ans, hs[j] + gs[s] << 1);
    }
    printf("%lld.%c%c\n", ans >> 2, "0257"[ans & 3], "05"[ans & 1]);
    return 0;
}