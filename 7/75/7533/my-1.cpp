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
const int MAX_V = 400000 + 5;

int N, Q;
int a[MAX_N], a_[MAX_N];
set<int> ap[MAX_N];
set<int>::iterator it;
int q[MAX_N][3];

void get_left_right(int k, int &l, int &r) {
    l = 0, r = N + 1;
    set<int>::iterator it1, it2;
    it1 = it2 = ap[a[k]].find(k);
    if (it1 != ap[a[k]].begin()) {
        l = *-- it1;
    }
    if (++ it2 != ap[a[k]].end()) {
        r = *it2;
    }
}

int V, D;
struct Point {
    int x[2];
    bool operator < (const Point &p) const {
        return x[0] < p.x[0] || x[0] == p.x[0] && x[1] < p.x[1];
    }
    bool operator == (const Point &p) const {
        return x[0] == p.x[0] && x[1] == p.x[1];
    }
} po[MAX_V];
struct KDTreeNode {
    Point p, ld, ru;
    int ls, rs;
    i64 val, sum;
} node[MAX_V];
bool cmp_by_dim(const Point &a, const Point &b) {
    return a.x[D] < b.x[D] || a.x[D] == b.x[D] && a.x[D ^ 1] < b.x[D ^ 1];
}
inline void kdtree_update_range(KDTreeNode &a, const KDTreeNode &b) {
    #define umin(a, b) (a = a < b ? a : b)
    #define umax(a, b) (a = a < b ? b : a)
    umin(a.ld.x[0], b.ld.x[0]);
    umin(a.ld.x[1], b.ld.x[1]);
    umax(a.ru.x[0], b.ru.x[0]);
    umax(a.ru.x[1], b.ru.x[1]);
}
int kdtree_build(int l, int r, int d) {
    int i = l + r >> 1;
    D = d, nth_element(po + l, po + i, po + r + 1, cmp_by_dim);
    node[i].p = node[i].ld = node[i].ru = po[i];

    
    if (l < i) {
        int ls = node[i].ls = kdtree_build(l, i - 1, d ^ 1);
        kdtree_update_range(node[i], node[ls]);
    }
    if (i < r) {
        int rs = node[i].rs = kdtree_build(i + 1, r, d ^ 1);
        kdtree_update_range(node[i], node[rs]);
    }
    return i;
}
void kdtree_modify(int l, int r, int d, const Point &p, int mv) {
    int i = l + r >> 1;
    if (node[i].p == p) {
        node[i].val += (p.x[1] - p.x[0]) * mv;
        node[i].sum += (p.x[1] - p.x[0]) * mv;
        return;
    }
    D = d;
    if (cmp_by_dim(p, node[i].p)) {
        kdtree_modify(l, i - 1, d ^ 1, p, mv);
    } else {
        kdtree_modify(i + 1, r, d ^ 1, p, mv);
    }
    node[i].sum = node[i].val + node[node[i].ls].sum + node[node[i].rs].sum;
}
inline bool check_ld_ru(const Point &a, const Point &b) {
    return a.x[0] <= b.x[0] && a.x[1] <= b.x[1];
}
i64 kdtree_query(int l, int r, const Point &ld, const Point &ru) {
    int i = l + r >> 1;
    if (check_ld_ru(ld, node[i].ld) && check_ld_ru(node[i].ru, ru)) {
        return node[i].sum;
    }
    if (!check_ld_ru(node[i].ld, ru) || !check_ld_ru(ld, node[i].ru)) {
        return 0;
    }
    i64 res = 0;
    if (check_ld_ru(ld, node[i].p) && check_ld_ru(node[i].p, ru)) {
        res += node[i].val;
    }
    if (l < i) {
        res += kdtree_query(l, i - 1, ld, ru);
    }
    if (i < r) {
        res += kdtree_query(i + 1, r, ld, ru);
    }
    return res;
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = a_[i] = read_int();
        ap[a[i]].insert(i);
    }
    for (int i = 1; i <= N; i ++) {
        set<int>::iterator it = ap[a[i]].upper_bound(i);
        if (it != ap[a[i]].end()) {
            po[++ V] = (Point) {i, *it};
        }
    }
    for (int i = 1; i <= Q; i ++) {
        int op = q[i][0] = read_int();
        int k = q[i][1] = read_int();
        int x = q[i][2] = read_int();
        if (op == 1) {
            int kl, kr;
            get_left_right(k, kl, kr);
            if (1 <= kl && kr <= N) po[++ V] = (Point) {kl, kr};
            ap[a[k]].erase(k);
            a[k] = x;
            ap[a[k]].insert(k);
            get_left_right(k, kl, kr);
            if (1 <= kl) po[++ V] = (Point) {kl, k};
            if (kr <= N) po[++ V] = (Point) {k, kr};
        }
    }
    for (int i = 1; i <= N; i ++) {
        ap[i].clear();
    }
    for (int i = 1; i <= N; i ++) {
        ap[a[i] = a_[i]].insert(i);
    }
    sort(po + 1, po + 1 + V);
    V = unique(po + 1, po + 1 + V) - po - 1;
    kdtree_build(1, V, 0);
    for (int i = 1; i <= N; i ++) {
        set<int>::iterator it = ap[a[i]].upper_bound(i);
        if (it != ap[a[i]].end()) {
            kdtree_modify(1, V, 0, (Point) {i, *it}, 1);
        }
    }
    for (int i = 1; i <= Q; i ++) {
        if (q[i][0] == 1) {
            int k = q[i][1], x = q[i][2], kl, kr;
            get_left_right(k, kl, kr);
            if (1 <= kl) kdtree_modify(1, V, 0, (Point) {kl, k}, -1);
            if (kr <= N) kdtree_modify(1, V, 0, (Point) {k, kr}, -1);
            if (1 <= kl && kr <= N) kdtree_modify(1, V, 0, (Point) {kl, kr}, 1);
            ap[a[k]].erase(k);
            a[k] = x;
            ap[a[k]].insert(k);
            get_left_right(k, kl, kr);
            if (1 <= kl && kr <= N) kdtree_modify(1, V, 0, (Point) {kl, kr}, -1);
            if (1 <= kl) kdtree_modify(1, V, 0, (Point) {kl, k}, 1);
            if (kr <= N) kdtree_modify(1, V, 0, (Point) {k, kr}, 1);
        } else {
            int l = q[i][1], r = q[i][2];
            i64 res = kdtree_query(1, V, (Point) {l, l}, (Point) {r, r});
            printf("%lld\n", res);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}