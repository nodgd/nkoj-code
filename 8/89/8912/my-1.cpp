#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const int MAX_N = 3000 + 5;
const f64 PI = 3.1415926535897932384626433832795;
const f64 EPS = 1e-8;

struct Point {
    f64 x, y;
};
f64 dis2(const Point &a, const Point &b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

int N, ans;
Point p[MAX_N];
f64 R, pl[MAX_N], pr[MAX_N];
f64 pa[MAX_N][MAX_N];

int main() {
    scanf("%d%lf", &N, &R);
    for (int i = 1; i <= N; i ++) {
        scanf("%lf%lf", &p[i].x, &p[i].y);
        for (int j = 1; j < i; j ++) {
            f64 a = atan2(p[j].y - p[i].y, p[j].x - p[i].x);
            pa[i][j] = a;
            a = a <= 0 ? a + PI : a - PI;
            pa[j][i] = a;
        }
    }
    for (int i = 1; i <= N; i ++) {
        pl[i] = -PI * 2, pr[i] = PI * 2;
        for (int j = 1, t = 0; j <= N; j ++) {
            f64 d2 = dis2(p[i], p[j]);
            if (d2 <= (R + EPS) * (R + EPS)) continue;
            f64 a = pa[i][j], b = asin(R / sqrt(d2));
            f64 l = a - b, r = a + b;
            if (t == 0) pl[i] = l, pr[i] = r, t = 1;
            else {
                if (l > pr[i] + EPS) l -= PI * 2, r -= PI * 2;
                if (r < pl[i] - EPS) l += PI * 2, r += PI * 2;
                pl[i] = max(pl[i], l), pr[i] = min(pr[i], r);
            }
            if (pr[i] - pl[i] < -EPS) break;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            f64 a = pa[i][j], b = pa[j][i];
            if (pl[i] > pr[i] + EPS) continue;
            if (pl[j] > pr[j] + EPS) continue;
            if (a > pr[i] + EPS) a -= PI * 2;
            if (a < pl[i] - EPS) a += PI * 2;
            if (a > pr[i] + EPS) continue;
            if (b > pr[j] + EPS) b -= PI * 2;
            if (b < pl[j] - EPS) b += PI * 2;
            if (b > pr[j] + EPS) continue;
            ans ++;
        }
    }
    printf("%d\n", ans);
    return 0;
}