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
    // printf("    add_edge: x=%d,y=%d\n", x, y);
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
        // printf("s=");
        // for (auto j: s) {
        //     printf("{%d}", j.i);
        // }
        // printf("\n");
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

    // for (int i = 1; i <= N; i ++) {
    //     printf("id[%d]=%d\n", i, id[i]);
    // }
}

struct SegmentNode {
    int min1, min2, max1, max2;
    void modify(int k, int t) {
        if (t == -1) {
            min1 = min2 = INF32;
            max1 = max2 = 0;
        } else {
            min1 = max1 = k;
            if (t) min2 = max2 = k;
        }
    }
} node[MAX_N << 2], qres;

#define mid (l + r >> 1)
SegmentNode operator + (const SegmentNode &a, const SegmentNode &b) {
    return (SegmentNode) {
        min(a.min1, b.min1),
        min(a.min2, b.min2),
        max(a.max1, b.max1),
        max(a.max2, b.max2)
    };
}
void segment_build(int i, int l, int r) {
    node[i].modify(0, -1);
    if (l < r) {
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
    }
}
void segment_modify(int i, int l, int r, int mp, int mv, int mt) {
    // if (i == 1) printf("    segment_modify: mp=%d, mv=%d, mt=%d\n", mp, mv, mt);
    if (l == r) return node[i].modify(mv, mt);
    mp <= mid ?
    segment_modify(i << 1, l, mid, mp, mv, mt) :
    segment_modify(i << 1 | 1, mid + 1, r, mp, mv, mt);
    node[i] = node[i << 1] + node[i << 1 | 1];
}
void segment_query(int i, int l, int r, int ql, int qr) {
    // printf("        segment_query: i=%d,l=%d,r=%d,  node=(%d,%d,%d,%d)\n", 
    //     i, l, r, node[i].min1, node[i].min2, node[i].max1, node[i].max2
    // );
    if (ql <= l && r <= qr) return qres = qres + node[i], (void)0;
    if (ql <= mid) segment_query(i << 1, l, mid, ql, qr);
    if (mid < qr) segment_query(i << 1 | 1, mid + 1, r, ql, qr);
}
#undef mid

void scanline2_check(int dir, int i) {
    // printf("    check: dir=%d,i=%d  pos=%d,mvt=%d,mvd=%d\n", dir, i, pos[i], mvt[i], mvd[i]);
    SegmentNode l, r;
    qres.modify(0, -1);
    if (1 < pos[i]) segment_query(1, 1, N, 1, pos[i] - 1);
    l = qres;
    qres.modify(0, -1);
    if (pos[i] < N) segment_query(1, 1, N, pos[i] + 1, N);
    r = qres;

    // printf("    check: l=(%d,%d,%d,%d), r=(%d,%d,%d,%d)\n", 
    //     l.min1, l.min2, l.max1, l.max2, r.min1, r.min2, r.max1, r.max2
    // );
    
    if (dir == 2) swap(l, r);
    if (l.min2 < mvt[i]) {
        ans = min(ans, l.min2);
    }
    // printf("    check: ans=%d\n", ans);
    if (mvd[i] == dir && r.max1 > mvt[i]) {
        ans = min(ans, mvt[i]);
    }
    // printf("    check: finish ans=%d\n", ans);
}
void scanline2(int dir) {
    segment_build(1, 1, N);
    for (int ii = 1; ii <= ne; ii ++) {
        int i = ev[ii].second & 0xfffff;

        // printf("ii=%d  i=%d\n", ii, i);

        if (ev[ii].second >> 30) {
            scanline2_check(dir, i);
            segment_modify(1, 1, N, pos[i], mvt[i], mvd[i] == dir);
        } else {
            segment_modify(1, 1, N, pos[i], 0, -1);
            scanline2_check(dir, i);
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

    // for (int i = 1; i <= N; i ++) {
    //     printf("line[%d]=(%d,%d)-(%d,%d)\n", i, line[i].u.x, line[i].u.y, line[i].v.x, line[i].v.y);
    // }
    // for (int i = 1; i <= ne; i ++) {
    //     printf("ev[%d]=(%d,%d,%d)\n", i, ev[i].first, ev[i].second >> 30, ev[i].second & 0xfffff);
    // }
    // fflush(stdout);

    scanline1();
    topological();
    scanline2(0);
    scanline2(2);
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
        // 向右0 向上1 向左2 向下3
        // printf("j=%d, mvt=%d, mvd=%d\n", j, mvt[j], mvd[j]);
    }
    ans = N + 1;
    solve_task1();
    solve_task1();
    printf("%d\n", ans);
    for (int i = 1; i <= N; i ++) {
        printf("%d 3\n", id[i]);
    }
    return 0;
}