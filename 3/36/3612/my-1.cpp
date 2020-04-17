#include <stdio.h>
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

typedef unsigned int u32;
typedef long long i64;

const int MAX_N = 100000 + 5;

#define umin(a, b) (a = a > b ? b : a)
#define umax(a, b) (a = a < b ? b : a)

int N, K, D, Root;
struct Point {
    i64 x[2];
    bool operator < (const Point &p) const {
        return x[D] < p.x[D];
    }
} p[MAX_N];

struct KDTreeNode {
    Point p, ld, ru;
    int d;
} node[MAX_N];

void update_range(KDTreeNode &a, KDTreeNode &b) {
    umin(a.ld.x[0], b.ld.x[0]);
    umin(a.ld.x[1], b.ld.x[1]);
    umax(a.ru.x[0], b.ru.x[0]);
    umax(a.ru.x[1], b.ru.x[1]);
}

int kdtree_build(int l, int r, int d) {
    int i = l + r >> 1;
    node[i].d = D = d;
    nth_element(p + l, p + i, p + r + 1);
    node[i].p = node[i].ld = node[i].ru = p[i];
    if (l < i) {
        int ls = kdtree_build(l, i - 1, !d);
        update_range(node[i], node[ls]);
    }
    if (i < r) {
        int rs = kdtree_build(i + 1, r, !d);
        update_range(node[i], node[rs]);
    }
    return i;
}

i64 get_dis2(Point &a, Point &b) {
    i64 dx = a.x[0] - b.x[0];
    i64 dy = a.x[1] - b.x[1];
    return dx * dx + dy * dy;
}
i64 get_max_dis2(KDTreeNode &a, Point &b) {
    i64 dx = max(b.x[0] - a.ld.x[0], a.ru.x[0] - b.x[0]);
    i64 dy = max(b.x[1] - a.ld.x[1], a.ru.x[1] - b.x[1]);
    return dx * dx + dy * dy;
}

int qi;
priority_queue<i64> pq;
void kdtree_search(int l, int r) {
    int i = l + r >> 1;
    if (r <= qi || l > r || pq.size() == K && get_max_dis2(node[i], p[qi]) <= -pq.top()) {
        return;
    }
    if (qi < i) {
        i64 tmp = get_dis2(node[i].p, p[qi]);
        if (pq.size() < K) {
            pq.push(-tmp);
        } else if (tmp > -pq.top()) {
            pq.pop();
            pq.push(-tmp);
        }
    }
    int d = node[i].d;
    if (p[qi].x[d] < node[i].p.x[d]) {
        kdtree_search(l, i - 1);
        kdtree_search(i + 1, r);
    } else {
        kdtree_search(i + 1, r);
        kdtree_search(l, i - 1);
    }
}

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i].x[0] = read_int();
        p[i].x[1] = read_int();
    }
    Root = kdtree_build(1, N, 0);
    for (qi = 1; qi <= N; qi ++) {
        kdtree_search(1, N);
    }
    printf("%lld\n", -pq.top());
    return 0;
}