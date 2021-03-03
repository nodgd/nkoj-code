#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 100 + 5;
const f64 EPS = 1e-9;

int N;
struct Point {
    f64 x, y;
    Point(f64 x_ = 0, f64 y_ = 0) : x(x_), y(y_) {}
    inline f64 norm() const {
        return sqrt(x * x + y * y);
    }
    inline Point operator + (const Point &b) const {
        return Point(x + b.x, y + b.y);
    }
    inline Point operator - (const Point &b) const {
        return Point(x - b.x, y - b.y);
    }
    inline Point operator * (f64 b) const {
        return Point(x * b, y * b);
    }
    inline f64 operator * (const Point &b) const {
        return x * b.y - b.x * y;
    }
    inline f64 operator % (const Point &b) const {
        return x * b.x + y * b.y;
    }
} a[MAX_N];
f64 d[MAX_N][MAX_N];

void check_rectangle(f64 &r1, f64 &r2, f64 r, int i, int j, int k) {
    Point o = (a[j] + a[k]) * 0.5;
    int ok = 0;
    for (int l = 1; l <= N; l ++) {
        if (l == i || l == j || l == k) continue;
        f64 r_ = (a[l] - o).norm();
        if (r_ < abs(r) - EPS) {
            return;
        } else if (r_ < abs(r) + EPS) {
            f64 t1 = (a[i] - a[j]) * (a[k] - a[j]);
            f64 t2 = (a[l] - a[j]) * (a[k] - a[j]);
            if (t1 * t2 < 0) {
                ok = 1;
            }
        }
    }
    if (ok) {
        if (r > 0) {
            r1 = min(r1, r);
        } else if (r < 0) {
            r2 = max(r2, r);
        }
    }
}
int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lf%lf", &a[i].x, &a[i].y);
        for (int j = 1; j < i; j ++) {
            d[j][i] = d[i][j] = (a[i] - a[j]).norm();
        }
    }
    f64 ans = -1;
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            f64 r1 = 1e9, r2 = -1e9;
            for (int k = j + 1; k <= N; k ++) {
                f64 c1 = (a[j] - a[i]) % (a[k] - a[i]);
                f64 c2 = (a[k] - a[j]) % (a[i] - a[j]);
                f64 c3 = (a[i] - a[k]) % (a[j] - a[k]);
                f64 c = min(min(c1, c2), c3);
                f64 t = (a[i] - a[k]) * (a[j] - a[k]);
                f64 s = t / (d[i][k] * d[j][k]);
                f64 r = d[i][j] / s * 0.5;
                if (c > 0) {
                    printf("c=%.6lf   i=%d,j=%d,k=%d,   r=%.6lf\n", c, i, j, k, r);
                    if (r > 0) {
                        r1 = min(r1, r);
                    } else if (r < 0) {
                        r2 = max(r2, r);
                    }
                } else {
                    if (c1 == 0) {
                        check_rectangle(r1, r2, r, i, j, k);
                    } else if (c2 == 0) {
                        check_rectangle(r1, r2, r, j, k, i);
                    } else {
                        check_rectangle(r1, r2, r, k, i, j);
                    }
                }
            }
            if (r1 < 1e9) ans = max(ans, r1);
            if (-r2 < 1e9) ans = max(ans, -r2);
        }
    }
    if (ans < 0) {
        printf("-1\n");
    } else {
        printf("%.6lf\n", ans);
    }
    return 0;
}