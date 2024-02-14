#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x10937);
int pid;
char fn[10000];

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

Point p[MAX_N];
Query q[MAX_N];

void gen_one(string filename, int N_, int R_) {
    sprintf(fn, "data/%s.in", filename.c_str());
    FILE *f = fopen(fn, "w");

    int T = 1;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        // 先搞个圆
        vector<Point> pc;
        int R = R_ * 0.99;
        for (int x = R, y = 0; x >= y; ) {  // 第一象限下半区
            pc.push_back(Point(x, y));
            x --, y = sqrt(1ll * R * R - 1ll * x * x);
        }
        for (int n = pc.size(), i = n - 1; i > 0; i --) {   // 第一象限上半区
            if (pc[i].x == pc[i].y) continue;
            pc.push_back(Point(pc[i].y, pc[i].x));
        }
        for (int n = pc.size(), i = 0; i < n; i ++) {   // 第二象限
            pc.push_back(Point(-pc[i].y, pc[i].x));
        }
        for (int n = pc.size(), i = 0; i < n; i ++) {   // 第三、第四象限
            pc.push_back(Point(-pc[i].x, -pc[i].y));
        }
        int N1 = pc.size();
        // fprintf(stderr, "N1=%d\n", N1);
        // 坐标范围R_=1e6时，N1=2319716


        // 求个凸包，凸包上三点共线的中间点也留下
        vector<Point> p;
        int N = 0;
        for (int i = 0; i < N1; i ++) {
            for (; N >= 2 && cross(p[N - 2], p[N - 1], pc[i]) < 0; p.pop_back(), N --);
            p.push_back(pc[i]), N ++;
        }
        // fprintf(stderr, "N=%d\n", N);
        //坐标范围R_=1e6时，N=128212，但是去掉三点共线后的严格凸包N=34236


        // N可能超了，删掉一些
        shuffle(p.begin(), p.end(), Rand);
        N = min(N, (int)(N_ * 0.9));
        p.resize(N);
        // N不够就再搞一些点
        set<Point> ps;
        for (int i = 0; i < N; i ++) {
            ps.insert(p[i]);
        }
        for (int x, y; N < N_ * 0.9 && N < R * 4; ) {    // 几乎在圆上的
            Point t;
            while (1) {
                x = Rand() % (R + 1);
                y = sqrt(1ll * R * R - 1ll * x * x);
                if (x > y) continue;
                if (Rand() & 1) swap(x, y);
                if (Rand() & 1) x = -x;
                if (Rand() & 1) y = -y;
                if (ps.count(t = Point(x, y))) continue;
                break;
            }
            p.push_back(t), N ++;
            ps.insert(t);
        }
        for (int x, y; N < N_; ) {  // 再搞点圆内的
            Point t;
            while (1) {
                x = Rand() % (R << 1 | 1) - R;
                y = Rand() % (R << 1 | 1) - R;
                if (1ll * x * x + 1ll * y * y > 1ll * R * R) continue;
                if (ps.count(t = Point(x, y))) continue;
                break;
            }
            p.push_back(t), N ++;
            ps.insert(t);
        }
        assert(N == N_ && N == (int)p.size());

        // 心情好，整体平移，但是只在输出的时候+dx,+dy
        int xl = INF32, xr = -INF32;
        int yl = INF32, yr = -INF32;
        for (int i = 0; i < N; i ++) {
            xl = min(xl, p[i].x);
            xr = max(xr, p[i].x);
            yl = min(yl, p[i].y);
            yr = max(yr, p[i].y);
        }
        int dx = Rand() % (R_ * 2 - (xr - xl) + 1) - R_ - xl;
        int dy = Rand() % (R_ * 2 - (yr - yl) + 1) - R_ - yl;
        // dx = dy = 0;
        // fprintf(stderr, "x=[%d,%d], y=[%d,%d], dx=%d, dy=%d\n", xl, xr, yl, yr, dx, dy);
        fprintf(stderr, "dx=%d, dy=%d\n", dx, dy);

        
        // 重新求凸包，把线段存下来，为生成询问做准备
        pc = p;
        sort(pc.begin(), pc.end());
        vector<Segment> seg;
        for (int f = 1; f >= -1; f -= 2) {
            vector<int> c;
            int n = 0;
            for (int i = 0; i < N; i ++) {
                for (; n >= 2 && cross(pc[c[n - 2]], pc[c[n - 1]], pc[i]) * f >= 0; c.pop_back(), n --);
                c.push_back(i), n ++;
            }
            for (int i = 0; i + 1 < n; i ++) {
                Segment t(pc[c[i]], pc[c[i + 1]]);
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
            if (Ns <= 2000) {
                for (int i = 0; i < Ns; i ++) {
                    f64 t = get_dis_one(o, seg[i].a, seg[i].b);
                    // fprintf(f, "%lf\n", t);
                    d = min(d, t);
                }
            } else {
                for (int i = k - 1000; i <= k + 1000; i ++) {
                    int ii = (i + Ns) % Ns;
                    f64 t = get_dis_one(o, seg[ii].a, seg[ii].b);
                    // fprintf(f, "%lf\n", t);
                    d = min(d, t);
                }
            }
            return d;
        };

        // 生成一堆询问x,y,r，还要保证r变化不超过1时答案不变
        int Q = N_;
        int R1 = R_ * 0.005;
        int R2 = R_ * 0.98;
        set<Query> qs;
        for (int i = 0; i < Q; i ++) {
            int ty = Rand() % 10, x, y, r;
            f64 r_ = -1;
            while (1) {
                if (ty < 1) {   // 完全随便问
                    x = Rand() % (R_ << 1 | 1) - R_;
                    y = Rand() % (R_ << 1 | 1) - R_;
                    r_ = get_dis(Point(x, y));
                    do {
                        r = Rand() % R_ + 1;
                    } while (abs(r - r_) < 1 + 1e-6);
                } else {        // 半径摸着凸包
                    if (ty < 4) {   // 圆心随意，
                        do {
                            x = Rand() % (R2 << 1 | 1) - R2;
                            y = Rand() % (R2 << 1 | 1) - R2;
                        } while (1ll * x * x + 1ll * y * y > 1ll * R2 * R2);
                    } else {        // 圆心几乎在中心
                        x = Rand() % (R1 << 1 | 1) - R1;
                        y = Rand() % (R1 << 1 | 1) - R1;
                    }
                    r_ = get_dis(Point(x, y));
                    if (Rand() & 1) {
                        r = ceil(r_ + 1);
                        for (; r < R_ && Rand() % 3 == 0; r ++);
                    } else {
                        r = floor(r_ - 1);
                        for (; r > 1 && Rand() % 3 == 0; r --);
                    }
                    x += dx, y += dy;
                }
                q[i].o = Point(x, y);
                q[i].r = r;
                if (!qs.count(q[i])) break; //不要完全重复询问
            }
            if (abs(r - r_) <= 100) {
                printf("i=%d, x=%d,y=%d, r_=%.3lf,r=%d\n", i, x, y, r_, r); 
            }
            qs.insert(q[i]);
        }

        // 输出到文件，同时检查合法性
        fprintf(f, "%d\n", N);
        for (int i = 0; i < N; i ++) {
            int x = p[i].x + dx, y = p[i].y + dy;
            fprintf(f, "%d %d\n", p[i].x + dx, p[i].y + dy);
            assert(-R_ <= x && x <= R_);
            assert(-R_ <= y && y <= R_);
        }
        fprintf(f, "%d\n", Q);
        for (int i = 0; i < Q; i ++) {
            int x = q[i].o.x, y = q[i].o.y, r = q[i].r;
            fprintf(f, "%d %d %d\n", x, y, r);
            assert(-R_ <= x && x <= R_);
            assert(-R_ <= y && y <= R_);
            assert(1 <= r && r <= R_);
        }
    }
    fclose(f);
    sprintf(fn, "std1.exe < data/%s.in > data/%s.ans", filename.c_str(), filename.c_str());
    system(fn);
}

int main() {
    gen_one("sub2-ex", 3e3, 1e6);
    gen_one("sub7-ex", 5e5, 1e6);
}