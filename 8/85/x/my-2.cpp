#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef unsigned long long u64;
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
    return 1ll * a.x * b.y - 1ll * a.y * b.x;
}

int N, n1, n2;
Point p[MAX_N], a[MAX_N], b[MAX_N];
Point f[MAX_2N], g[MAX_2N], h[MAX_2N];
i64 fs[MAX_2N], gs[MAX_2N], hs[MAX_2N];
int hlast[MAX_2N], hnext[MAX_2N], hn, hh[MAX_N];
i64 ans;
int ans_fs, ans_gs;

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%d%d", &p[i].x, &p[i].y);
        // printf("P%d=(%d,%d)\n", i, p[i].x, p[i].y);
    }
    for (int i = N - 1; i >= 0; i --) {
        p[i] = p[i] - p[0];
        ans += p[i] * p[i + 1];
    }
    printf("ans0=%lld.%02d0\n", ans >> 2, (ans & 3) * 25);
    n1 = N >> 1, n2 = N - n1;
    // printf("n1=%d, n2=%d\n", n1, n2);
    for (int i = 0; i < n1; i ++) {
        a[i] = p[i + 1] - p[i];

        // printf("i=%d, a=(%d,%d)\n", i, a[i].x, a[i].y);

        Point pp = p[i + 1] - p[0];
        for (int s = 0, i2 = 1 << i; s < i2; s ++) {
            f[s + i2] = f[s] + a[i];
            
            fs[s + i2] = fs[s] + f[s] * a[i];
            fs[s] += (pp - f[s]) * a[i];
        }
    }
    for (int s = 0; s < 1 << n1; s ++) {
        int z = ((u64)f[s].x << 32 ^ (u64)f[s].y) % P, j;
        
        // printf("s=0x%x, f[s]=(%d,%d) fs=%lld z=%d\n", s, f[s].x, f[s].y, fs[s], z);

        for (j = hlast[z]; j; j = hnext[j]) {
            if (h[j].x == f[s].x && h[j].y == f[s].y) {
                break;
            }
        }
        if (!j) {
            hlast[z] = j = ++ hn;
            h[j] = f[s], hs[j] = fs[s];
            hh[j] = s;
        }
        // hs[j] = min(hs[j], fs[s]);
        if (hs[j] > fs[s]) {
            // printf("    j=%d, hs=%lld, fs=%lld\n", j, hs[j], fs[s]);
            hs[j] = fs[s];
            hh[j] = s;
        }
    }
    for (int i = 0; i < n2; i ++) {
        // printf("i=%d, b=(%d,%d)\n", i, b[i].x, b[i].y);

        b[i] = p[N - i - 1] - p[N - i];
        Point pp = p[N - i - 1] - p[N];
        for (int s = 0, i2 = 1 << i; s < i2; s ++) {
            g[s + i2] = g[s] + b[i];
            gs[s + i2] = gs[s] + b[i] * g[s];
            gs[s] += b[i] * (pp - g[s]);
        }
    }
    // printf("hs[12]=%lld\n", hs[12]);
    for (int s = 0; s < 1 << n2; s ++) {
        int z = ((u64)g[s].x << 32 ^ (u64)g[s].y) % P, j;

        // printf("s=%d,  g=(%d,%d) gs=%lld z=%d\n", s, g[s].x, g[s].y, gs[s], z);

        for (j = hlast[z]; j; j = hnext[j]) {
            if (h[j].x == g[s].x && h[j].y == g[s].y) {
                break;
            }
        }
        if (j) {
            //ans = min(ans, hs[j] + gs[s] << 1);
            if (ans > hs[j] + gs[s] << 1) {
                ans = hs[j] + gs[s] << 1;
                ans_fs = hh[j], ans_gs = s;
                // printf("update ans: j=%d, hh=0x%x, h=(%d,%d),hs=%lld, s=0x%x, g=(%d,%d),gs=%lld\n", 
                //     j, hh[j], h[j].x, h[j].y, hs[j], s, g[s].x, g[s].y, gs[s]
                // );
            }
        }
    }
    printf("%lld.%02d0\n", ans >> 2, (ans & 3) * 25);
    // printf("ans_fs=0x%x, ans_gs=0x%x\n", ans_fs, ans_gs);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}