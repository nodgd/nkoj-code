#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const int MAX_N = 100 + 5;
const int R = 500;

template<typename Ty> 
struct Point {
    Ty x, y;
    Point() : x(0), y(0) {}
    Point(Ty x_, Ty y_) : x(x_), y(y_) {}
    Point(const Point<Ty> &t) : x(t.x), y(t.y) {}
    Point operator + (const Point &t) const { return Point(x + t.x, y + t.y); }
    Point operator - (const Point &t) const { return Point(x - t.x, y - t.y); }
    Ty operator * (const Point &t) const { return x * t.y - t.x * y; }
    Ty operator % (const Point &t) const { return x * t.x + y * t.y; }
    bool operator < (const Point &t) const { return x < t.x || x == t.x && y < t.y; }
    bool operator == (const Point &t) const { return x == t.x && y == t.y; }
};
template<typename Ty>
struct Line {
    Point<Ty> p, q;
    Line() {}
    Line(const Point<Ty> &p_, const Point<Ty> &q_) : p(p_), q(q_) {}
    Line(const Line<Ty> &t) : p(t.p), q(t.q) {}
    Ty operator * (const Line &t) const { return (q - p) * (t.q - t.p); }
    bool operator < (const Line &t) const { 
        Ty v = *this * t;
        return v ? v < 0 : (q - p) * (t.p - p) < 0;
    }
};

void init_line(vector<Line<int>> &a, vector<Line<int>> &bu, vector<Line<int>> &bd) {
    auto check_one_line = [&] (Point<int> p, Point<int> q, int i, int j) -> void {
        if (p == q) return;
        int ok = 1;
        for (int k = 0; k < a.size() && ok; k ++) {
            if (k == i || k == j) continue;
            ok &= (q - p) * (a[k].p - p) <= 0 || (q - p) * (a[k].q - p) <= 0;
        }
        if (!ok) return;
        (p < q ? bu : bd).push_back(Line<int>(p, q));
    };
    for (int i = 0; i < a.size(); i ++) {
        for (int j = 0; j < a.size(); j ++) {
            if (i == j) continue;
            check_one_line(a[i].p, a[j].p, i, j);
            check_one_line(a[i].p, a[j].q, i, j);
            check_one_line(a[i].q, a[j].p, i, j);
            check_one_line(a[i].q, a[j].q, i, j);
        }
    }
}
void half_plain(vector<Line<int>> &b, int ty) {
    for (int i = 0; i < b.size() && ty == -1; i ++) {
        b[i].p.x *= -1, b[i].p.y *= -1;
        b[i].q.x *= -1, b[i].q.y *= -1;
    }
    sort(b.begin(), b.end());
    // printf("b=\n");
    // for (auto l: b) {
    //     printf("(%d,%d) (%d,%d)\n", l.p.x * ty, l.p.y * ty, l.q.x * ty, l.q.y * ty);
    // }
    // printf("\n");
    vector<int> w;
    w.push_back(0);
    for (int i = 1; i < b.size(); i ++) {
        if (w.size() && b[w.back()] * b[i] == 0) w.pop_back();
        while (w.size() >= 2) {
            auto &l1 = b[w[w.size() - 2]], &l2 = b[w[w.size() - 1]], &l3 = b[i];
            int s2p = (l2.q - l1.p) * (l2.p - l1.p);
            int s2q = (l2.p - l1.q) * (l2.q - l1.q);
            int s3p = (l3.q - l1.p) * (l3.p - l1.p);
            int s3q = (l3.p - l1.q) * (l3.q - l1.q);
            assert(s2p + s2q >= 0), assert(s3p + s3q >= 0);
            if (s2p * (s3p + s3q) < s3p * (s2p + s2q)) break;
            w.pop_back();
        }
        w.push_back(i);
    }
    // printf("b::w=\n");
    // for (auto i: w) {
    //     auto l = b[i];
    //     printf("(%d,%d) (%d,%d)\n", l.p.x * ty, l.p.y * ty, l.q.x * ty, l.q.y * ty);
    // }
    // printf("\n");
    vector<Line<int>> b_;
    for (int i: w) b_.push_back(b[i]);
    b = b_;
    for (int i = 0; i < b.size() && ty == -1; i ++) {
        b[i].p.x *= -1, b[i].p.y *= -1;
        b[i].q.x *= -1, b[i].q.y *= -1;
    }
}
void to_convex(vector<Point<f64>> &c, vector<Line<int>> &b, int ty) {
    for (int i = 0; i < b.size() && ty == -1; i ++) {
        b[i].p.x *= -1, b[i].p.y *= -1;
        b[i].q.x *= -1, b[i].q.y *= -1;
    }
    Line<int> l = b[0], l2;
    if (l.p.x < l.q.x) {
        f64 y = 1.0 * (l.q.y - l.p.y) / (l.q.x - l.p.x) * (-R - l.p.x) + l.p.y;
        c.push_back(Point<f64>(-R, y));
    } else {
        f64 x = 1.0 * (l.q.x - l.p.x) / (l.q.y - l.p.y) * (-R - l.p.y) + l.p.x;
        c.push_back(Point<f64>(x, -R));
    }
    for (int i = 1; i < b.size(); i ++) {
        l = b[i - 1], l2 = b[i];
        int sp = (l2.q - l.p) * (l2.p - l.p);
        int sq = (l2.p - l.q) * (l2.q - l.q);
        f64 x = 1.0 * (l.p.x * sq + l.q.x * sp) / (sp + sq);
        f64 y = 1.0 * (l.p.y * sq + l.q.y * sp) / (sp + sq);
        c.push_back(Point<f64>(x, y));
    }
    if (l = b.back(), 1) {
        f64 y = 1.0 * (l.q.y - l.p.y) / (l.q.x - l.p.x) * (R - l.p.x) + l.p.y;
        c.push_back(Point<f64>(R, y));
    }
    for (int i = 0; i < c.size() && ty == -1; i ++) {
        c[i].x *= -1, c[i].y *= -1;
    }
}
f64 get_area(vector<Point<f64>> &cu, vector<Point<f64>> &cd) {
    reverse(cd.begin(), cd.end());

    // printf("cu=");
    // for (auto p: cu) {
    //     printf("(%.2lf,%.2lf)", p.x, p.y);
    // }
    // printf("\n");
    // printf("cd=");
    // for (auto p: cd) {
    //     printf("(%.2lf,%.2lf)", p.x, p.y);
    // }
    // printf("\n");

    f64 res = 0, xl = -R, xr;
    auto get = [] (const Point<f64> &a1, const Point<f64> &a2, f64 bx) -> Point<f64> {
        f64 by = (a1.y * (a2.x - bx) + a2.y * (bx - a1.x)) / (a2.x - a1.x);
        return Point<f64>(bx, by);
    };
    for (int i = 0, j = 0; i + 1 < cu.size() && j + 1 < cd.size(); xl = xr) {
        if (cu[i + 1].x <= xl) { 
            i ++;
        } else if (cd[j + 1].x <= xl) {
            j ++;
        } else {
            xr = min(cu[i + 1].x, cd[j + 1].x);
            Point<f64> u1 = get(cu[i], cu[i + 1], xl);
            Point<f64> u2 = get(cu[i], cu[i + 1], xr);
            Point<f64> d1 = get(cd[j], cd[j + 1], xl);
            Point<f64> d2 = get(cd[j], cd[j + 1], xr);
            // printf("i=%d,j=%d, xl=%.2lf, y=[%.2lf,%.2lf], xr=%.2lf, y=[%.2lf,%.2lf]\n",
            //     i, j, xl, d1.y, u1.y, xr, d2.y, u2.y
            // );
            if (u1.y >= d1.y && u2.y >= d2.y) {
                res += (u1.y - d1.y + u2.y - d2.y) * (xr - xl) * 0.5;
            } else if (u1.y >= d1.y) {
                f64 xm = (xl * (d2.y - u2.y) + xr * (u1.y - d1.y)) / (d2.y - u2.y + u1.y - d1.y);
                res += (u1.y - d1.y) * (xm - xl) * 0.5;
            } else if (u2.y >= d2.y) {
                f64 xm = (xl * (d2.y - u2.y) + xr * (u1.y - d1.y)) / (d2.y - u2.y + u1.y - d1.y);
                res += (u2.y - d2.y) * (xr - xm) * 0.5;
            }
        }
        // printf("    i=%d,j=%d, xl=%.2lf, xr=%.2lf, res=%.2lf\n", i, j, xl, xr, res);
    }
    return res;
}

int main() {
    int N;
    vector<Line<int>> a, bu, bd;
    
    scanf("%d", &N);
    a.resize(N);
    for (int i = 0; i < N; i ++) {
        scanf("%d%d%d%d", &a[i].p.x, &a[i].p.y, &a[i].q.x, &a[i].q.y);
    }
    init_line(a, bu, bd);
    half_plain(bu, 1);
    half_plain(bd, -1);
    vector<Point<f64>> cu, cd;
    to_convex(cu, bu, 1);
    to_convex(cd, bd, -1);
    f64 ans = get_area(cu, cd);
    printf("%.12lf\n", ans);
    return 0;
}