#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const int MAX_N = 3000 + 5;
const f64 PI = 3.1415926535897932384626433832795;
const f64 EPS = 1e-10;

struct Point {
    f64 x, y;
    Point() : x(0), y(0) {}
    Point(f64 x_, f64 y_) : x(x_), y(y_) {}
    Point operator + (const Point &b) const {
        return Point(x + b.x, y + b.y);
    }
    Point operator - (const Point &b) const {
        return Point(x - b.x, y - b.y);
    }
    f64 operator * (const Point &b) const {
        return x * b.y - y * b.x;
    }
    f64 operator % (const Point &b) const {
        return x * b.x + y * b.y;
    }
};
f64 dis2(const Point &a, const Point &b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

int N, ans;
Point p[MAX_N];
f64 R, d[MAX_N][MAX_N];

int main() {
    scanf("%d%lf", &N, &R);
    for (int i = 1; i <= N; i ++) {
        scanf("%lf%lf", &p[i].x, &p[i].y);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j < i; j ++) {
            d[i][j] = sqrt(dis2(p[i], p[j]));
            d[j][i] = d[i][j];
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            int ok = 1;
            for (int k = 1; k <= N && ok; k ++) {
                // printf("    i=%d,j=%d,k=%d: dij=%lf,dik=%lf,djk=%lf\n", i, j, k, d[i][j], d[i][k], d[j][k]);
                if (d[i][k] <= R + EPS || d[j][k] <= R + EPS) continue;
                f64 ti = (p[k] - p[i]) % (p[j] - p[i]);
                f64 tj = (p[k] - p[j]) % (p[i] - p[j]);
                f64 t = abs((p[i] - p[k]) * (p[j] - p[k])) / d[i][j];
                // printf("    ti=%lf, tj=%lf, t=%lf\n", ti, tj, t);
                if (ti >= -EPS && tj >= -EPS && t <= R + EPS) continue;
                ok = 0;
            }
            // printf("i=%d,j=%d, ok=%d\n", i, j, ok);
            if (ok) printf("i=%d,j=%d\n", i, j);
            ans += ok;
        }
    }
    printf("%d\n", ans);
    return 0;
}