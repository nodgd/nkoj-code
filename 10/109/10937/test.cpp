#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef double f64;
const int MAX_N = 500000 + 5;
const int INF32 = 1e9;

struct Point {
    int x, y;
    
    Point() : x(0), y(0) {}
    Point(int x_, int y_) : x(x_), y(y_) {}
    Point(const Point &v) : x(v.x), y(v.y) {}

    Point& operator = (const Point &b) { x = b.x; y = b.y; return *this; }
    bool operator == (const Point &b) const { return x == b.x && y == b.y; }
    bool operator < (const Point &b) const { return x < b.x || x == b.x && y < b.y; }
    Point operator + (const Point &b) const { return Point(x + b.x, y + b.y); }
    Point operator - (const Point &b) const { return Point(x - b.x, y - b.y); }
    Point operator * (int b) const { return Point(x * b, y * b); }
    i64 operator * (const Point &b) const { return 1ll * x * b.y - 1ll * y * b.x; }
    i64 operator % (const Point &b) const { return 1ll * x * b.x + 1ll * y * b.y; }
    i64 length2() const { return 1ll * x * x + 1ll * y * y; }
};
i64 cross(Point &a, Point &b, Point &c) {
    return (b - a) * (c - a);
}
struct Segment {
    Point a, b;
    f64 g;
    Segment() {}
    Segment(const Point &a_, const Point &b_) : a(a_), b(b_) {
        g = atan2(a.y, a.x);
    }
    bool operator < (const Segment &s) const {
        return g < s.g;
    }
};
struct Query {
    Point o;
    int r;
    bool operator < (const Query &q) const {
        return r < q.r || r == q.r && o < q.o;
    }
};

int T, N, Q;
Point p[MAX_N];
Query q[MAX_N];

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        for (int i = 0; i < N; i ++) {
            scanf("%d%d", &p[i].x, &p[i].y);
        }

        // 先平移回去！
        int xl = INF32, xr = -INF32;
        int yl = INF32, yr = -INF32;
        for (int i = 0; i < N; i ++) {
            xl = min(xl, p[i].x);
            xr = max(xr, p[i].x);
            yl = min(yl, p[i].y);
            yr = max(yr, p[i].y);
        }
        int dx = (xl + xr) / 2;
        int dy = (yl + yr) / 2;
        fprintf(stderr, "dx=%d, dy=%d\n", dx, dy);
        for (int i = 0; i < N; i ++) {
            p[i].x -= dx;
            p[i].y -= dy;
        }
        sort(p, p + N);

        // 求凸包
        vector<Segment> seg;
        for (int f = 1; f >= -1; f -= 2) {
            vector<int> c;
            int n = 0;
            for (int i = 0; i < N; i ++) {
                for (; n >= 2 && cross(p[c[n - 2]], p[c[n - 1]], p[i]) * f >= 0; c.pop_back(), n --);
                c.push_back(i), n ++;
            }
            for (int i = 0; i + 1 < n; i ++) {
                Segment t(p[c[i]], p[c[i + 1]]);
                if (f == 1) swap(t.a, t.b);
                assert(t.a * t.b > 0);
                seg.push_back(t);
            }
        }
        sort(seg.begin(), seg.end());
        int Ns = seg.size();
        fprintf(stderr, "Ns=%d\n", Ns);
        // for (int i = 0; i < Ns; i ++) {
        //     printf("seg[%d]=(%d,%d)(%d,%d)\n", i, seg[i].a.x, seg[i].a.y, seg[i].b.x, seg[i].b.y);
        // }
        // exit(0);

        // 点到线段的距离
        auto get_dis_one = [&] (const Point &o, const Point &a, const Point &b) -> f64 {
            // fprintf(f, "o=(%d,%d), a=(%d,%d), b=(%d,%d)\n", o.x, o.y, a.x, a.y, b.x, b.y);
            if ((o - a) % (b - a) <= 0) {
                return sqrt((o - a).length2());
            } else if ((o - b) % (a - b) <= 0) {
                return sqrt((o - b).length2());
            } else {
                i64 s = abs((o - a) * (b - a));
                f64 l = sqrt((a - b).length2());
                return s / l;
            }
        };
        // 点到凸包的距离
        auto get_dis = [&] (const Point &o) -> f64 {
            f64 d = INF32;
            Segment os(o, o);
            int k = lower_bound(seg.begin(), seg.end(), os) - seg.begin();
            const int Range = 1000;
            if (Ns <= Range * 2) {
                for (int i = 0; i < Ns; i ++) {
                    f64 t = get_dis_one(o, seg[i].a, seg[i].b);
                    d = min(d, t);
                }
            } else {
                for (int i = k - Range; i <= k + Range; i ++) {
                    int ii = (i + Ns) % Ns;
                    f64 t = get_dis_one(o, seg[ii].a, seg[ii].b);
                    d = min(d, t);
                }
            }
            return d;
        };

        scanf("%d", &Q);
        for (int i = 0; i < Q; i ++) {
            int x, y, r;
            scanf("%d%d%d", &x, &y, &r);
            f64 r_ = get_dis(Point(x - dx, y - dy));
            // if (abs(r - r_) > 100) continue;
            printf("i=%d, x=%d,y=%d, r_=%.3lf,r=%d\n", i, x, y, r_, r);
            if (abs(r - r_) < 1) {
                printf("!!!\n");
            } else if (abs(r - r_) < 5) {
                // printf("%%%\n");
            }
            fflush(stdout);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}