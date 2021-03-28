#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 50 + 5;
const f64 EPS = 1e-9;

struct Point {
    f64 x, y;
    Point() : x(0), y(0) {}
    Point(f64 x_, f64 y_) : x(x_), y(y_) {}
};
inline Point operator + (const Point &a, const Point &b) {
    return Point(a.x + b.x, a.y + b.y);
}
inline Point operator - (const Point &a, const Point &b) {
    return Point(a.x - b.x, a.y - b.y);
}
inline Point operator * (const Point &a, f64 b) {
    return Point(a.x * b, a.y * b);
}
inline f64 operator * (const Point &a, const Point &b) {
    return a.x * b.y - a.y * b.x;
}
inline f64 operator % (const Point &a, const Point &b) {
    return a.x * b.x + a.y * b.y;
}
inline bool operator == (const Point &a, const Point &b) {
    return abs(a.x - b.x) < EPS && abs(a.y - b.y) < EPS;
}

int N;
f64 ans[50 + 5];
Point tr[50 + 5][3];
vector<f64> ex;

struct Segment {
    Point a, b;
    int t;
    Segment() {}
    Segment(const Point &a_, const Point &b_, int t_) : a(a_), b(b_), t(t_) {}
};
inline bool operator < (const Segment &s, const Segment &t) {
    if (abs(s.a.y - t.a.y) > EPS) return s.a.y < t.a.y;
    return s.b.y < t.b.y;
}
vector<Segment> es;

void new_intersection(const Point &a, const Point &b, const Point &c, const Point &d) {
    if (a == b || c == d) return;
    if (max(a.x, b.x) <= min(c.x, d.x)) return;
    if (max(c.x, d.x) <= min(a.x, b.x)) return;
    if (max(a.y, b.y) <= min(c.y, d.y)) return;
    if (max(c.y, d.y) <= min(a.y, b.y)) return;
    if (((c - a) * (d - a)) * ((c - b) * (d - b)) >= 0) return;
    if (((a - c) * (b - c)) * ((a - d) * (b - d)) >= 0) return;
    f64 s = abs((c - a) * (d - a)), t = abs((c - b) * (d - b));
    Point e = (a * t + b * s) * (1.0 / (s + t));
    ex.push_back(e.x);
}
void new_segment(f64 xl, f64 xr, const Point &a, const Point &b) {
    if (abs(a.x - b.x) < EPS) return;
    if (max(a.x, b.x) <= xl + EPS) return;
    if (xr - EPS <= min(a.x, b.x)) return;
    f64 s = xl - a.x, t = b.x - xl;
    Point c = (a * t + b * s) * (1.0 / (s + t));
    s = xr - a.x, t = b.x - xr;
    Point d = (a * t + b * s) * (1.0 / (s + t));
    es.push_back(Segment(c, d, a.x < b.x ? 1 : -1));
}
int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            scanf("%lf%lf", &tr[i][j].x, &tr[i][j].y);
            ex.push_back(tr[i][j].x);
        }
        if ((tr[i][1] - tr[i][0]) * (tr[i][2] - tr[i][0]) < 0) {
            swap(tr[i][1], tr[i][2]);
        }
        for (int ii = 1; ii < i; ii ++) {
            for (int j = 0; j < 3; j ++) {
                for (int jj = 0; jj < 3; jj ++) {
                    new_intersection(tr[i][j], tr[i][(j + 1) % 3], tr[ii][jj], tr[ii][(jj + 1) % 3]);
                }
            }
        }
    }
    sort(ex.begin(), ex.end());
    f64 xl = ex[0], xr = ex[0];
    for (int ii = 1; ii < (int) ex.size(); xl = xr, ii ++) {
        if (ex[ii] <= xl + EPS) continue;
        xr = ex[ii];
        for (int i = 1; i <= N; i ++) {
            for (int j = 0; j < 3; j ++) {
                new_segment(xl, xr, tr[i][j], tr[i][(j + 1) % 3]);
            }
        }
        sort(es.begin(), es.end());
        for (int i = 1, k = es[0].t; i < (int) es.size(); k += es[i].t, i ++) {
            ans[k] += 0.5 * (xr - xl) * (es[i].a.y - es[i - 1].a.y + es[i].b.y - es[i - 1].b.y);
        }
        es.clear();
    }
    for (int k = 1; k <= N; k ++) {
        printf("%.4lf\n", ans[k]);
    }
    return 0;
}