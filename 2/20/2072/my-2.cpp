#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 100 + 5;
const f64 EPS = 1e-9;

int N;
f64 z[MAX_N];
f64 d[MAX_N][MAX_N];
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

int find_point(const Point &p) {
    for (int i = 1; i <= N; i ++) {
        if (a[i].x == p.x && a[i].y == p.y) {
            return i;
        }
    }
    return 0;
}
Point get_center(int i, int j, int k) {
    f64 r = a[j].x - a[i].x;
    f64 s = a[j].y - a[i].y;
    f64 t = z[j] - z[i];
    f64 u = a[k].x - a[i].x;
    f64 v = a[k].y - a[i].y;
    f64 w = z[k] - z[i];
    f64 o = r * v - s * u;
    f64 p = t * v - s * w;
    f64 q = r * w - t * u;
    return Point(p / o, q / o);
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lf%lf", &a[i].x, &a[i].y);
        z[i] = a[i] % a[i] * 0.5;
        for (int j = 1; j < i; j ++) {
            d[j][i] = d[i][j] = (a[i] - a[j]).norm();
        }
    }
    f64 ans = -1;
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            for (int k = j + 1; k <= N; k ++) {
                f64 s = abs((a[i] - a[k]) * (a[j] - a[k]));
                if (s < EPS) continue;
                f64 r = d[i][j] * d[i][k] * d[j][k] / s * 0.5;
                if (r < ans) continue;
                f64 c1 = (a[j] - a[i]) % (a[k] - a[i]);
                f64 c2 = (a[k] - a[j]) % (a[i] - a[j]);
                f64 c3 = (a[i] - a[k]) % (a[j] - a[k]);
                if (c1 < 0 || c2 < 0 || c3 < 0) continue;
                if (c1 == 0 && !find_point(a[j] + a[k] - a[i])) continue;
                if (c2 == 0 && !find_point(a[k] + a[i] - a[j])) continue;
                if (c3 == 0 && !find_point(a[i] + a[j] - a[k])) continue;
                Point o = get_center(i, j, k);
                int ok = 1;
                for (int l = 1; l <= N; l ++) {
                    if ((a[l] - o).norm() < r - EPS) {
                        ok = 0;
                    }
                }
                if (ok) ans = max(ans, r);
            }
        }
    }
    if (ans < 0) {
        printf("-1\n");
    } else {
        printf("%.6lf\n", ans);
    }
    return 0;
}