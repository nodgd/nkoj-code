#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

typedef long long i64;
const int MAX_N = 100000 + 5;
const int INF32 = 1e9;

struct Point {
    int x, y;
    Point() : x(0), y(0) {}
    Point(int x_, int y_) : x(x_), y(y_) {}
    Point operator + (const Point &b) const {
        return Point(x + b.x, y + b.y);
    }
    Point operator - (const Point &b) const {
        return Point(x - b.x, y - b.y);
    }
    i64 operator * (const Point &b) const {
        return 1ll * x * b.y - 1ll * y * b.x;
    }
    i64 operator % (const Point &b) const {
        return 1ll * x * b.x + 1ll * y * b.y;
    }
};

int N;
struct Line {
    Point u, v;
    Line() {}
} line[MAX_N];

int mvk[MAX_N], mvd[MAX_N], mvt[MAX_N], ans, ne;
pair<int,int> ev[MAX_N << 1];
struct LineId {
    int i;
    LineId() {}
    LineId(int i_) : i(i_) {}
    bool operator < (const LineId & b) const {
        const Line &s = line[i], &t = line[b.i];
        if (s.u.y < t.u.y) {
            return (t.u - s.u) * (s.v - s.u) > 0;
        } else {
            return (t.v - t.u) * (s.u - t.u) > 0;
        }
    }
};
set<LineId> s; 
int E, elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 2];
int deg[MAX_N], id[MAX_N], pos[MAX_N];
int *q = id, qh, qt;

void add_edge(int x, int y) {
    E ++, e[E].y = y, e[E].next = elast[x], elast[x] = E;
}
void scanline1() {
    set<LineId>::iterator it, it_;
    s.clear();
    for (int ii = 1; ii <= ne; ii ++) {
        int i = ev[ii].second & 0xfffff;
        if (ev[ii].second >> 30) {
            it = s.insert(LineId(i)).first;
            if (it != s.begin()) {
                it_ = it, it_ --;
                add_edge(it_->i, i);
            }
            if (it != --s.end()) {
                it_ = it, it_ ++;
                add_edge(i, it_->i);
            }
        } else {
            it = s.find(LineId(i));
            if (it != s.begin()) {
                it_ = it, it_ --;
                add_edge(it_->i, i);
            }
            if (it != --s.end()) {
                it_ = it, it_ ++;
                add_edge(i, it_->i);
            }
            s.erase(it);
        }
    }
}
void topological() {
    for (int i = 1; i <= E; i ++) {
        deg[e[i].y] ++;
    }
    qh = qt = 1;
    for (int i = 1; i <= N; i ++) {
        if (!deg[i]) {
            q[qt ++] = i;
        }
    }
    while (qh != qt) {
        int u = q[qh ++];
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (!-- deg[v]) {
                q[qt ++] = v;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        pos[id[i]] = i;
        elast[i] = 0;
    }
    E = 0;
}

struct SegmentTree {
    int n, f[MAX_N << 2][3];
    void init(int n_) {
        for (n = 1; n < n_ + 2; n <<= 1);
        for (int i = 1; i < n << 1; i ++) {
            f[i][0] = -INF32, f[i][1] = -INF32, f[i][2] = -INF32;
        }
    }
    void modify(int p, int v0, int v1, int v2) {
        p += n, f[p][0] = v0, f[p][1] = v1, f[p][2] = v2;
        for (; p >>= 1; ) {
            f[p][0] = max(f[p << 1][0], f[p << 1 | 1][0]);
            f[p][1] = max(f[p << 1][1], f[p << 1 | 1][1]);
            f[p][2] = max(f[p << 1][2], f[p << 1 | 1][2]);
        }
    }
    int query_prefix(int r, int i) {
        int v = -INF32;
        for (r += n + 1; r > 1; r >>= 1) {
            if (r & 1) v = max(v, f[r ^ 1][i]);
        }
        return v;
    }
    int query_suffix(int l, int i) {
        int v = -INF32;
        for (l += n - 1; l > 1; l >>= 1) {
            if (~l & 1) v = max(v, f[l ^ 1][i]);
        }
        return v;
    }
} seg;

void scanline2_check(int i) {
    int mn0 = -seg.query_prefix(pos[i] - 1, 1);
    if (mn0 < mvt[i]) ans = min(ans, mvt[i]);
    int mn1 = -seg.query_suffix(pos[i] + 1, 2);
    if (mn1 < mvt[i]) ans = min(ans, mvt[i]);
    if (mvd[i] == 0) {
        int mx = seg.query_suffix(pos[i] + 1, 0);
        if (mx > mvt[i]) ans = min(ans, mvt[i]);
    } else if (mvd[i] == 2) {
        int mx = seg.query_prefix(pos[i] - 1, 0);
        if (mx > mvt[i]) ans = min(ans, mvt[i]);
    }
}
void scanline2() {
    for (int ii = 1; ii <= ne; ii ++) {
        int i = ev[ii].second & 0xfffff;
        if (ev[ii].second >> 30) {
            scanline2_check(i);
            int v1 = mvd[i] == 0 ? -mvt[i] : -INF32;
            int v2 = mvd[i] == 2 ? -mvt[i] : -INF32;
            seg.modify(pos[i], mvt[i], v1, v2);
        } else {
            seg.modify(pos[i], -INF32, -INF32, -INF32);
            scanline2_check(i);
        }
    }
}

void solve_task1() {
    ne = 0;
    for (int i = 1; i <= N; i ++) {
        if (line[i].u.y > line[i].v.y) {
            swap(line[i].u, line[i].v);
        }
        ev[++ ne] = make_pair(line[i].u.y, i | 1 << 30);
        ev[++ ne] = make_pair(line[i].v.y, i);
    }
    sort(ev + 1, ev + 1 + ne);
    scanline1();
    topological();
    scanline2();
    for (int i = 1; i <= N; i ++) {
        swap(line[i].u.x, line[i].u.y);
        swap(line[i].v.x, line[i].v.y);
        mvd[i] ^= 1;
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int x1 = read_int(), y1 = read_int();
        int x2 = read_int(), y2 = read_int();
        line[i].u = Point(x1, y1);
        line[i].v = Point(x2, y2);
    }
    for (int i = 1; i <= N; i ++) {
        int j = read_int();
        mvk[i] = j;
        mvt[mvk[i]] = i;
        mvd[j] = read_int();
        mvd[j] = (6 - mvd[j]) & 3;
    }
    ans = N + 1;
    seg.init(N);
    solve_task1();
    solve_task1();
    printf("%d\n", ans);
    for (int i = 1; i <= N; i ++) {
        printf("%d 3\n", id[i]);
    }
    return 0;
}