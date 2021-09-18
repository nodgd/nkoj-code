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

const int MAX_N = 100000 + 5;
const int INF32 = 1e9;
const int P = 1000000007;
typedef pair<int,int> p32;

int N, C, Q;
int fath[MAX_N], son[MAX_N], bro[MAX_N];
int dep[MAX_N], dfn[MAX_N][2], dfn_, id[MAX_N];

void dfs_init(int u) {
    dep[u] = dep[fath[u]] + 1;
    dfn[u][0] = ++ dfn_, id[dfn_] = u;
    for (int v = son[u]; v; v = bro[v]) {
        dfs_init(v);
    }
    dfn[u][1] = dfn_;
}

struct Point {
    int x[2];
    Point() {}
    Point(int x0, int x1) {
        x[0] = x0, x[1] = x1;
    }
};
namespace KDTree {
    struct Node {
        Point p, ld, ru, co, lz;
    };
    Point p[MAX_N];
    Node node[MAX_N];
    int D;
    
    inline void umin(int &a, int b) {
        a = a > b ? b : a;
    }
    inline void umax(int &a, int b) {
        a = a < b ? b : a;
    }
    inline void umax(Point &a, const Point &b) {
        if (a.x[1] < b.x[1]) a = b;
    }
    bool cmp_nth(const Point &a, const Point &b) {
        return a.x[D] < b.x[D];
    }
    inline bool cmp_eq(const Point &a, const Point &b) {
        return a.x[0] == b.x[0] && a.x[1] == b.x[1];
    }
    inline bool cmp_leq(const Point &a, const Point &b) {
        return a.x[0] <= b.x[0] && a.x[1] <= b.x[1];
    }

    void update_range(int i, int j) {
        Node &a = node[i], &b = node[j];
        umin(a.ld.x[0], b.ld.x[0]);
        umin(a.ld.x[1], b.ld.x[1]);
        umax(a.ru.x[0], b.ru.x[0]);
        umax(a.ru.x[1], b.ru.x[1]);
    }
    int build(int l, int r, int d) {
        int i = l + r >> 1;
        D = d, nth_element(p + l, p + i, p + r + 1, cmp_nth);
        node[i].p = node[i].ld = node[i].ru = p[i];
        node[i].co = node[i].lz = Point(1, 0);
        if (l < i) update_range(i, build(l, i - 1, d ^ 1));
        if (i < r) update_range(i, build(i + 1, r, d ^ 1));
        return i;
    }
    void modify(int l, int r, const Point &ld, const Point &ru, const Point &mv) {
        int i = l + r >> 1;
        if (!cmp_leq(node[i].ld, ru) || !cmp_leq(ld, node[i].ru)) {
            return;
        }
        if (cmp_leq(ld, node[i].ld) && cmp_leq(node[i].ru, ru)) {
            node[i].co = mv;
            node[i].lz = mv;
            return;
        }
        if (cmp_leq(ld, node[i].p) && cmp_leq(node[i].p, ru)) {
            node[i].co = mv;
        }
        if (l < i) modify(l, i - 1, ld, ru, mv);
        if (i < r) modify(i + 1, r, ld, ru, mv);
    }
    void query(int l, int r, const Point &qp, Point &res) {
        int i = l + r >> 1;
        if (!cmp_leq(node[i].ld, qp) || !cmp_leq(qp, node[i].ru)) {
            return;
        }
        if (cmp_eq(node[i].p, qp)) {
            umax(res, node[i].co);
        } else {
            umax(res, node[i].lz);
            if (l < i) query(l, i - 1, qp, res);
            if (i < r) query(i + 1, r, qp, res);
        }
    }
}

int main() {
    for (int T = read_int(); T --; ) {
        N = read_int(), C = read_int(), Q = read_int();
        for (int i = 2; i <= N; i ++) {
            fath[i] = read_int();
            bro[i] = son[fath[i]];
            son[fath[i]] = i;
        }
        dfs_init(1);
        for (int i = 1; i <= N; i ++) {
            KDTree::p[i] = Point(dfn[i][0], dep[i]);
        }
        KDTree::build(1, N, 0);
        int ans = 0;
        for (int i = 1; i <= Q; i ++) {
            int a = read_int(), l = read_int(), c = read_int();
            if (c) {
                KDTree::modify(1, N, Point(dfn[a][0], dep[a]), Point(dfn[a][1], dep[a] + l), Point(c, i));
            } else {
                Point res = (Point) {1, 0};
                KDTree::query(1, N, Point(dfn[a][0], dep[a]), res);
                ans = (ans + 1ll * i * res.x[0]) % P;
            }
        }
        printf("%lld\n", ans);
        for (int i = 1; i <= N; i ++) {
            son[i] = 0;
        }
        dfn_ = 0;
    }
    return 0;
}