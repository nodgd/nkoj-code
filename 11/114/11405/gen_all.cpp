#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11405);
int pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 200000 + 5;

struct Point {
    int x, y;
    Point() : x(0), y(0) {}
    Point(int x_, int y_) : x(x_), y(y_) {}
    bool operator < (const Point &t) const {
        return x < t.x || x == t.x && y < t.y;
    }
    Point operator + (const Point &t) const {
        return Point(x + t.x, y + t.y);
    }
    Point operator - (const Point &t) const {
        return Point(x - t.x, y - t.y);
    }
};
int cross(const Point &a, const Point &b, const Point &c) {
    i64 t = 1ll * (b.x - a.x) * (c.y - a.y) - 1ll * (c.x - a.x) * (b.y - a.y);
    return t > 0 ? 1 : t < 0 ? -1 : 0;
}

struct Query {
    int v, a, b;
    i64 c;
    Query() {}
    Query(int v_, int a_, int b_, i64 c_) : v(v_), a(a_), b(b_), c(c_) {}
};

namespace Solver {
    int N;
    Point a[MAX_N];
    struct Shop {
        int mp, mc;
        vector<Point> p;
        vector<Point> c;
        void build();
        Point query(int qa, int qb);
    } b[MAX_N];

    void Shop::build() {
        assert(mp == (int)p.size() && mp > 0);
        sort(p.begin(), p.end());
        int k = 0;
        for (int i = 0; i < mp; i ++) {
            if (p[i].y >= p[k].y) k = i;
        }
        c.clear(), c.push_back(p[k]), mc = 1;
        for (int i = k + 1; i < mp; i ++) {
            for (; mc >= 2 && cross(c[mc - 2], c[mc - 1], p[i]) >= 0; c.pop_back(), mc --);
            c.push_back(p[i]), mc ++;
        }
    }
    Point Shop::query(int qa, int qb) {
        int l = 0, r = mc - 1;
        while (l < r) {
            int mid = l + r >> 1;
            int x = c[mid + 1].x - c[mid].x;
            int y = c[mid + 1].y - c[mid].y;
            i64 t = 1ll * qa * x + 1ll * qb * y;
            if (t > 0) {
                l = mid + 1;
            } else {
                r = mid;
            }
        }
        return c[l];
    }

    void run() {
        FILE *f = fopen(fn, "r");
        fscanf(f, "%d", &N);
        for (int i = 1; i <= N; i ++) {
            fscanf(f, "%d%d", &a[i].x, &a[i].y);
            if (i == N) break;
            fscanf(f, "%d", &b[i].mp);
            b[i].p.resize(b[i].mp);
            for (int j = 0; j < b[i].mp; j ++) {
                fscanf(f, "%d%d", &b[i].p[j].x, &b[i].p[j].y);
            }
            b[i].build();
        }
        fclose(f);
    }
}


void gen_one_1(int N, int SR, int Q) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int r[MAX_N];
    for (int i = 1; i < N; i ++) r[i] = 1;
    for (int i = N; i <= SR; i ++) {
        int j = Rand() % (N - 1) + 1;
        if (Rand() % 3 == 0) j = log2(j + 1);
        j = max(min(j, N - 1), 1);
        r[j] ++;
    }
    shuffle(r + 1, r + N, Rand);

    int X1 = 1e9;
    int X2 = 5000;

    fprintf(f, "%d\n", N);
    for (int i = 1, x, y; i <= N; i ++) {
        x = Rand() % (X1 + 1);
        y = Rand() % (X1 + 1);
        fprintf(f, "%d %d\n", x, y);
        if (i == N) break;
        fprintf(f, "%d ", r[i]);
        for (int j = 1; j <= r[i]; j ++) {
            x = Rand() % (X2 + 1);
            y = Rand() % (X2 + 1);
            fprintf(f, "%d %d%c", x, y, j < r[i] ? ' ' : '\n');
        }
    }
    fclose(f);
    Solver::run();

    vector<Query> q;
    static Point bp[MAX_N];
    static int sx[MAX_N], sy[MAX_N];
    int Bn = 1000, Bs = (Q - 1) / Bn + 1;
    for (int k = 1; k <= Bn; k ++) {
        int a, b;
        a = Rand() % X1 + 1;
        b = Rand() % X1 + 1;
        if (k == 1) a = 0;
        if (k == 2) b = 0;

        sx[0] = sy[0] = 0;
        for (int i = 1; i < N; i ++) {
            bp[i] = Solver::b[i].query(a, b);
            sx[i] = sx[i - 1] + bp[i].x;
            sy[i] = sy[i - 1] + bp[i].y;
        }
        for (int j = 1; j <= Bs; j ++) {
            int v = max(max(Rand() % N, Rand() % N), Rand() % N) + 1;
            i64 c = 1;
            for (int i = Rand() % 100 + 1; i >= 1; i --) {
                int u = Rand() % v + 1;
                int x = Solver::a[u].x + sx[v - 1] - sx[u - 1];
                int y = Solver::a[u].y + sy[v - 1] - sy[u - 1];
                i64 c_ = 1ll * a * x + 1ll * b * y;
                c = max(c, c_);
            }
            c = min(c, (i64)1e18);
            if (Rand() % 100 == 0) c = 1e18;
            q.push_back(Query(v, a, b, c));
        }
    }
    shuffle(q.begin(), q.end(), Rand);
    assert(q.size() >= Q);

    f = fopen(fn, "a");
    fprintf(f, "%d\n", Q);
    for (int i = 0; i < Q; i ++) {
        fprintf(f, "%d %d %d %lld\n", q[i].v, q[i].a, q[i].b, q[i].c);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_one_2(int N, int SR, int Q) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    assert(SR == N - 1 << 1);

    int X1 = 1e9, X2 = 5000;
    static vector<Point> vb;
    function<void(int,int,int,int)> init_conq = [&] (int xu, int yu, int xd, int yd) -> void {
        int xm = xu + xd, ym = yu + yd;
        if (xm <= X2 && ym <= X2) {
            init_conq(xu, yu, xm, ym);
            vb.push_back((Point){xm, ym});
            init_conq(xm, ym, xd, yd);
        }
    };
    if (vb.empty()) {
        vb.push_back(Point(0, 1));
        init_conq(0, 1, 1, 0);
        vb.push_back(Point(1, 0));
        printf("vb.size=%d\n", (int)vb.size());
    }


    static Point a[MAX_N], aa[MAX_N], bb[MAX_N];
    static int ai[MAX_N];
    set<int> as;
    for (int i = 2; i <= N; i ++) {
        do {
            ai[i] = Rand() % (int)vb.size();
        } while (as.count(ai[i]));
        as.insert(ai[i]);
    }
    sort(ai + 2, ai + 1 + N, greater<int>());
    int X3 = X1 / (N - 1);
    a[1] = Point(0, X1);
    for (int i = 2; i <= N; i ++) {
        int dx = vb[ai[i]].x;
        int dy = vb[ai[i]].y;
        int t = X3 / max(dx, dy);
        for (; t > 1 && Rand() % 5 == 0; t --);
        a[i].x = a[i - 1].x + dx * t;
        a[i].y = a[i - 1].y - dy * t;
    }
    printf("a[N]=(%d,%d)\n", a[N].x, a[N].y);
    assert(a[N].x <= X1 && a[N].y >= 0);
    for (int i = 1; i <= N; i ++) {
        a[i].y -= a[N].y;
        aa[i] = a[i];
    }
    shuffle(aa + 1, aa + 1 + N, Rand);

    as.clear();
    for (int i = 1; i < N; i ++) {
        do {
            ai[i] = Rand() % (int)vb.size();
        } while (as.count(ai[i]));
        as.insert(ai[i]);
        bb[i] = vb[ai[i]];
        int t = X2 / max(bb[i].x, bb[i].y);
        for (; t > 1 && Rand() % 5 == 0; t --);
        bb[i].x *= t;
        bb[i].y *= t;
    }
    
    fprintf(f, "%d\n", N);
    for (int i = 1, x, y; i <= N; i ++) {
        fprintf(f, "%d %d\n", a[i].x, a[i].y);
        if (i == N) break;
        int x1, y1, x2, y2;
        x1 = Rand() % (X2 - bb[i].x + 1);
        y1 = X2 - Rand() % (X2 - bb[i].y + 1);
        x2 = x1 + bb[i].x;
        y2 = y1 - bb[i].y;
        assert(0 <= x1 && x1 < x2 && x2 <= X2);
        assert(0 <= y2 && y2 < y1 && y1 <= X2);
        if (Rand() & 1) swap(x1, x2), swap(y1, y2);
        fprintf(f, "2 %d %d %d %d\n", x1, y1, x2, y2);
    }
    fclose(f);
    Solver::run();

    vector<Query> q;
    static Point bp[MAX_N];
    static int sx[MAX_N], sy[MAX_N];
    int Bn = Q, Bs = (Q - 1) / Bn + 1;
    for (int k = 1; k <= Bn; k ++) {
        int a, b;
        a = Rand() % X1 + 1;
        b = Rand() % X1 + 1;
        if (k == 1) a = 0;
        if (k == 2) b = 0;

        sx[0] = sy[0] = 0;
        for (int i = 1; i < N; i ++) {
            bp[i] = Solver::b[i].query(a, b);
            sx[i] = sx[i - 1] + bp[i].x;
            sy[i] = sy[i - 1] + bp[i].y;
        }
        for (int j = 1; j <= Bs; j ++) {
            int v = max(max(Rand() % N, Rand() % N), Rand() % N) + 1;
            i64 c = 1;
            for (int i = Rand() % 1000 + 1; i >= 1; i --) {
                int u = Rand() % v + 1;
                int x = Solver::a[u].x + sx[v - 1] - sx[u - 1];
                int y = Solver::a[u].y + sy[v - 1] - sy[u - 1];
                i64 c_ = 1ll * a * x + 1ll * b * y;
                c = max(c, c_);
            }
            c = min(c, (i64)1e18);
            if (Rand() % 100 == 0) c = 1e18;
            q.push_back(Query(v, a, b, c));
        }
    }
    shuffle(q.begin(), q.end(), Rand);
    assert(q.size() >= Q);

    f = fopen(fn, "a");
    fprintf(f, "%d\n", Q);
    for (int i = 0; i < Q; i ++) {
        fprintf(f, "%d %d %d %lld\n", q[i].v, q[i].a, q[i].b, q[i].c);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one_1(2e4, 2e4, 2e4);
    gen_one_1(2e4, 2e5, 2e4);
    gen_one_1(1e5, 2e5, 2e5);
    gen_one_1(2e5, 2e5, 2e5);

    gen_one_2(1e4 + 1, 2e4, 2e4);
    gen_one_2(1e5 + 1, 2e5, 2e5);
}