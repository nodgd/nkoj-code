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

int N, M, D, lastans;
int a[MAX_N], al[MAX_N], ar[MAX_N], alast[MAX_N];
struct Point {
    int x[3], val;
    bool operator < (const Point &p) const {
        return x[D] < p.x[D];
    }
} p[MAX_N];

struct KDTreeNode {
    Point p, ld, ru;
    int max;
} node[MAX_N];

#define umin(a, b) (a = a > b ? b : a)
#define umax(a, b) (a = a < b ? b : a)
void update_range(KDTreeNode &a, const KDTreeNode &b) {
    umin(a.ld.x[0], b.ld.x[0]);
    umin(a.ld.x[1], b.ld.x[1]);
    umin(a.ld.x[2], b.ld.x[2]);
    umax(a.ru.x[0], b.ru.x[0]);
    umax(a.ru.x[1], b.ru.x[1]);
    umax(a.ru.x[2], b.ru.x[2]);
    umax(a.max, b.max);
}
int kdtree_build(int l, int r, int d) {
    int i = l + r >> 1;
    D = d;
    nth_element(p + l, p + i, p + r + 1);
    node[i].p = node[i].ld = node[i].ru = p[i];
    node[i].max = p[i].val;
    if (l < i) {
        int ls = kdtree_build(l, i - 1, d < 2 ? d + 1 : 0);
        update_range(node[i], node[ls]);
    }
    if (i < r) {
        int rs = kdtree_build(i + 1, r, d < 2 ? d + 1 : 0);
        update_range(node[i], node[rs]);
    }
    return i;
}

Point ld, ru;
inline bool check(const Point &a, const Point &b) {
    return a.x[0] <= b.x[0] && a.x[1] <= b.x[1] && a.x[2] <= b.x[2];
}
void kdtree_query(int l, int r) {
    int i = l + r >> 1;
    if (l > r || node[i].max <= lastans ||
        !check(node[i].ld, ru) || !check(ld, node[i].ru)) {
        return;
    }
    if (check(ld, node[i].ld) && check(node[i].ru, ru)) {
        umax(lastans, node[i].max);
        return;
    }
    if (check(ld, node[i].p) && check(node[i].p, ru)) {
        umax(lastans, node[i].p.val);
    }
    kdtree_query(l, i - 1);
    kdtree_query(i + 1, r);
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        al[i] = alast[a[i]];
        alast[a[i]] = i;
        ar[al[i]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        p[i].x[0] = al[i];
        p[i].x[1] = i;
        p[i].x[2] = ar[i] ? ar[i] : N + 1;
        p[i].val = a[i];
    }
    kdtree_build(1, N, 0);
    for (int i = 1; i <= M; i ++) {
        int l = read_int();
        int r = read_int();
        l = (l + lastans) % N + 1;
        r = (r + lastans) % N + 1;
        swap(l, l > r ? r : l);
        ld.x[0] = 0;        ru.x[0] = l - 1;
        ld.x[1] = l;        ru.x[1] = r;
        ld.x[2] = r + 1;    ru.x[2] = N + 1;
        lastans = 0;
        kdtree_query(1, N);
        printf("%d\n", lastans);
    }
    return 0;
}