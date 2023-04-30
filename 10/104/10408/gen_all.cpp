#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(10408);
int sid, pid;
char fn[1000];

typedef long long i64;
typedef double f64;
const int MAX_N = 100000 + 5;
const int MAX_Q = 150000 + 5;
const f64 PI = acos(-1);

int N, Q, C;
struct Point {
    int x, y;
    Point() {}
    Point(int x_, int y_) : x(x_), y(y_) {}
    bool operator < (const Point &b) const {
        return x < b.x || x == b.x && y < b.y;
    }
    Point operator - (const Point &b) const {
        return Point(x - b.x, y - b.y);
    }
    int operator * (const Point &b) const {
        i64 _ = 1ll * x * b.y - 1ll * y * b.x;
        return _ > 0 ? 1 : _ < 0 ? -1 : 0;
    }
} qry[MAX_Q];
struct Segment {
    Point s, t;
} seg[MAX_N];

bool check_intersect(const Segment &a, const Segment &b) {
    if (max(a.s.x, a.t.x) < min(b.s.x, b.t.x)) return 0;
    if (min(a.s.x, a.t.x) > max(b.s.x, b.t.x)) return 0;
    if (max(a.s.y, a.t.y) < min(b.s.y, b.t.y)) return 0;
    if (min(a.s.y, a.t.y) > max(b.s.y, b.t.y)) return 0;
    if (((a.s - b.s) * (a.t - b.s)) * ((a.s - b.t) * (a.t - b.t)) > 0) return 0;
    if (((b.s - a.s) * (b.t - a.s)) * ((b.s - a.t) * (b.t - a.t)) > 0) return 0;
    return 1;
}

void gen_line_sumlen() {
    printf("gen_line_sumlen\n");
    fflush(stdout);

    static int len[MAX_N];
    int sumlen = 1e6;
    for (int i = 1; i <= N; i ++) len[i] = 1;
    for (int i = 1, j; i <= sumlen * 0.99 - N; i ++) len[Rand() % N + 1] ++;

    f64 sumlen_;
    do {
        sumlen_ = 0;
        set<Point> sp;
        for (int i = 1; i <= N; i ++) {
            int x1, y1, x2, y2;
            vector<Point> vp;
            while (1) {
                vp.clear();
                x1 = Rand() % (C << 1 | 1) - C;
                y1 = Rand() % (C << 1 | 1) - C;
                f64 a = 1.0 * Rand() / Rand.max() * PI * -0.5;
                x2 = round(len[i] * cos(a));
                y2 = round(len[i] * sin(a));
                x2 += x1, y2 += y1;
                if (x2 <= x1 || x2 > C) continue;
                if (y2 >= y1 || y2 < -C) continue;
                int ok = 1;
                if (x2 - x1 >= y1 - y2) {
                    for (int x = x1; x <= x2 && ok; x ++) {
                        f64 y = y1 + 1.0 * (x - x1) / (x2 - x1) * (y2 - y1);
                        Point p1(x, floor(y)), p2(x, ceil(y));
                        if (sp.count(p1) || sp.count(p2)) ok = 0;
                        vp.push_back(p1), vp.push_back(p2);
                    }
                } else {
                    for (int y = y1; y >= y2 && ok; y --) {
                        f64 x = x1 + 1.0 * (y - y1) / (y2 - y1) * (x2 - x1);
                        Point p1(floor(x), y), p2(ceil(x), y);
                        if (sp.count(p1) || sp.count(p2)) ok = 0;
                        vp.push_back(p1), vp.push_back(p2);
                    }
                }
                if (!ok) continue;
                break;
            }
            for (const Point &p: vp) sp.insert(p);
            seg[i].s = Point(x1, y1);
            seg[i].t = Point(x2, y2);
            sumlen_ += sqrt(1.0 * (x2 - x1) * (x2 - x1) + 1.0 * (y2 - y1) * (y2 - y1));
        }
        printf("sumlen_=%.10lf\n", sumlen_);
    } while (sumlen_ > sumlen);
}
void gen_line_45deg() {
    printf("gen_line_45deg\n");
    fflush(stdout);

    const int nz = 30;
    map<int,int> num;
    vector<int> good;
    for (int i = 1; i <= nz; i ++) {
        int z = Rand() % (C * 2 + 1) - C * 1;
        good.push_back(z);
    }
    for (int i = 1, z; i <= N; i ++) {
        if (Rand() % 3) {
            z = Rand() % (C * 3 + 1) - C * 1.5;
        } else {
            z = good[Rand() % nz];
        }
        !num.count(z) ? num[z] = 1 : ++ num[z];
    }

    // printf("num=");
    // for (auto it = num.begin(); it != num.end(); it ++) {
    //     printf("(%d,%d) ", it->first, it->second);
    // }
    // printf("\n");
    // fflush(stdout);

    int nseg = 0;
    for (auto it = num.begin(); it != num.end(); it ++) {
        int z = it->first, n = it->second;
        int xl = max(-C, z - C), xr = min(C, z + C);
        assert(xr - xl + 1 >= n * 2);
        vector<int> vx;
        set<int> sx;
        for (int i = 0, x; i < n * 2; i ++) {
            do {
                x = Rand() % (xr - xl + 1) + xl;
            } while (sx.count(x));
            vx.push_back(x);
            sx.insert(x);
        }
        sort(vx.begin(), vx.end());
        for (int i = 0; i < n; i ++) {
            Segment now;
            now.s.x = vx[i << 1];
            now.s.y = z - vx[i << 1];
            now.t.x = vx[i << 1 | 1];
            now.t.y = z - vx[i << 1 | 1];
            seg[++ nseg] = now;
        }
    }
    shuffle(seg + 1, seg + 1 + N, Rand);
}
void gen_line_normal() {
    vector<Point> lu, rd;
    int U = N == 50 ? 2 : N == 5000 ? 50 : 400;

    printf("gen_line_normal: N=%d, U=%d\n", N, U);
    fflush(stdout);

    while (1) {
        lu.clear(), rd.clear();
        lu.push_back(Point(-C, -C + 1));
        lu.push_back(Point(C - 1, C));
        rd.push_back(Point(-C + 1, -C));
        rd.push_back(Point(C, C - 1));
        set<int> sp;
        for (int i = 1, p; i < U; i ++) {
            do {
                p = Rand() % (C * 4 + 1);
                if (i == 1) p = Rand() % (C * 2 + 1);
            } while (p <= 1 || p >= C * 4 - 1 || sp.count(p));
            if (p <= C * 2) {
                lu.push_back(Point(-C, -C + p));
            } else {
                lu.push_back(Point(p - C * 3, C));
            }
            sp.insert(p);
        }
        sp.clear();
        for (int i = 1, p; i < U; i ++) {
            do {
                p = Rand() % (C * 4 + 1);
                if (i == 1) p = Rand() % (C * 2 + 1);
            } while (p <= 1 || p >= C * 4 - 1 || sp.count(p));
            if (p <= C * 2) {
                rd.push_back(Point(-C + p, -C));
            } else {
                rd.push_back(Point(C, p - C * 3));
            }
            sp.insert(p);
        }
        assert(lu.size() == U + 1);
        assert(rd.size() == U + 1);

        // printf("lu=");
        // for (auto p: lu) printf("(%d,%d) ", p.x, p.y);
        // printf("\n");
        // printf("rd=");
        // for (auto p: rd) printf("(%d,%d) ", p.x, p.y);
        // printf("\n");
        // exit(0);

        int ok = 1;
        sort(lu.begin(), lu.end());
        sort(rd.begin(), rd.end());
        for (int i = 0; i <= U && ok; i ++) {
            if (lu[i].x >= rd[i].x) ok = 0;
            if (lu[i].y <= rd[i].y) ok = 0;
        }
        if (ok) break;
    }

    // printf("lu=");
    // for (auto p: lu) printf("(%d,%d) ", p.x, p.y);
    // printf("\n");
    // printf("rd=");
    // for (auto p: rd) printf("(%d,%d) ", p.x, p.y);
    // printf("\n");
    // fflush(stdout);


    vector<int> num(U, 0);
    vector<int> good_num;
    set<int> sgd;
    const int ngd = U == 2 ? 2 : U / 10;
    for (int i = 1, j; i <= ngd; i ++) {
        do {
            j = Rand() % U;
        } while (sgd.count(j));
        good_num.push_back(j);
        sgd.insert(j);
    }
    for (int i = 1, j; i <= N; i ++) {
        if (Rand() % 3) {
            int jj[3];
            jj[0] = Rand() % U;
            jj[1] = Rand() % U;
            jj[2] = Rand() % U;
            sort(jj, jj + 3);
            j = jj[1];
        } else {
            j = good_num[Rand() % ngd];
        }
        num[j] ++;
    }

    // printf("num=");
    // for (int n: num) printf("%d,", n);
    // printf("\n");
    // fflush(stdout);

    int nseg = 0;
    for (int i = 0; i < U; i ++) {
        Point lu0 = lu[i], lu1 = lu[i + 1];
        Point rd0 = rd[i], rd1 = rd[i + 1];
        int n = num[i];
        vector<Segment> vseg;
        auto rand_y = [&] (int x) -> int {
            int yl = ceil(lu0.y + 1.0 * (x - lu0.x) / (rd0.x - lu0.x) * (rd0.y - lu0.y));
            int yr = floor(lu1.y + 1.0 * (x - lu1.x) / (rd1.x - lu1.x) * (rd1.y - lu1.y));
            yl = max(yl, -C);
            yr = min(yr, C);
            int y = Rand() % (yr - yl + 1) + yl;
            return y;
        };
        auto rand_segment = [&] () -> Segment {
            int xl = lu0.x, xr = rd1.x;
            int x1, y1, x2, y2;
            do {
                x1 = Rand() % (xr - xl + 1) + xl;
                x2 = Rand() % (xr - xl + 1) + xl;
                if (x1 > x2) swap(x1, x2);
                y1 = rand_y(x1);
                y2 = rand_y(x2);
            } while (x1 >= x2 || y1 <= y2);
            Segment tmp;
            tmp.s = Point(x1, y1);
            tmp.t = Point(x2, y2);
            return tmp;
        };
        for (int j = 0; j < n; j ++) {
            Segment now;
            while (1) {
                now = rand_segment();
                int ok = 1;
                for (auto &tmp: vseg) {
                    if (check_intersect(tmp, now)) {
                        ok = 0;
                        break;
                    }
                }
                if (ok) break;
            }
            vseg.push_back(now);
        }
        assert(vseg.size() == n);
        for (auto tmp: vseg) {
            seg[++ nseg] = tmp;
        }
    }
    assert(nseg == N);
}

void gen_one(int N_, int Q_, int Ty = 0) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, Q = Q_;
    C = 3e5;
    if (Ty == 0) gen_line_normal();
    if (Ty == 3) gen_line_sumlen();
    if (Ty == 4) gen_line_45deg();

    set<Point> sq;
    for (int i = 1; i <= Q; i ++) {
        do {
            if (Rand() % 3) {
                qry[i].x = Rand() % (C + 1);
                qry[i].y = Rand() % (C + 1);
            } else {
                qry[i].x = Rand() % (C << 1 | 1) - C;
                qry[i].y = Rand() % (C << 1 | 1) - C;
            }
        } while (sq.count(qry[i]));
        sq.insert(qry[i]);
    }
    // if (sid == 5) {
    //     for (int i = 1; i <= N && i <= 20; i ++) {
    //         printf("segment((%d,%d),(%d,%d))\n", seg[i].s.x, seg[i].s.y, seg[i].t.x, seg[i].t.y);
    //     }
    // }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d %d %d\n", seg[i].s.x, seg[i].s.y, seg[i].t.x, seg[i].t.y);
    }
    fprintf(f, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        fprintf(f, "%d %d\n", qry[i].x, qry[i].y);
    }
    fclose(f);
    // sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    // system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(50, 50);

    sid = 2, pid = 0;
    gen_one(5000, 5000);
    
    sid = 3, pid = 0;
    gen_one(100000, 150000, 3);

    sid = 4, pid = 0;
    gen_one(100000, 150000, 4);

    sid = 5, pid = 0;
    gen_one(100000, 150000);

    return 0;
}