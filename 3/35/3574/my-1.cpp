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

const int MAX_N = 50000 + 5;

#define umax(a, b) (a = a < b ? b : a)
#define umin(a, b) (a = a > b ? b : a)

int N, M, D, Root;
struct Point {
    int x[2];
    bool operator < (const Point &p) const {
        return x[D] < p.x[D];
    }
} p[MAX_N];

struct KDTreeNode {
    Point p, ld, ru;
    int son[2];
    int val, sum, cnt;
    int lzm, lza;
    inline void modify(int m, int a) {
        val = val * m + a;
        sum = sum * m + a * cnt;
        lzm *= m;
        lza = lza * m + a;
    }
} node[MAX_N];

void update_range(KDTreeNode &a, KDTreeNode &b) {
    umin(a.ld.x[0], b.ld.x[0]);
    umin(a.ld.x[1], b.ld.x[1]);
    umax(a.ru.x[0], b.ru.x[0]);
    umax(a.ru.x[1], b.ru.x[1]);
}

int kdtree_build(int l, int r, int d) {
    int i = l + r >> 1;
    D = d;
    nth_element(p + l, p + i, p + r + 1);
    node[i].p = node[i].ld = node[i].ru = p[i];
    // printf("l=%d,r=%d,i=%d, p=(%d,%d)\n", l, r, i, p[i].x[0], p[i].x[1]);
    node[i].cnt = r - l + 1;
    node[i].lzm = 1;
    if (l < i) {
        node[i].son[0] = kdtree_build(l, i - 1, !d);
        update_range(node[i], node[node[i].son[0]]);
    }
    if (i < r) {
        node[i].son[1] = kdtree_build(i + 1, r, !d);
        update_range(node[i], node[node[i].son[1]]);
    }
    return i;
}

void kdtree_pushdown(int i) {
    int m = node[i].lzm, a = node[i].lza, s;
    node[i].lzm = 1;
    node[i].lza = 0;
    if (s = node[i].son[0]) {
        node[s].modify(m, a);
    }
    if (s = node[i].son[1]) {
        node[s].modify(m, a);
    }
}

inline bool check(Point &ld, Point &ru) {   //检查ld是否在ru的左下方
    return ld.x[0] <= ru.x[0] && ld.x[1] <= ru.x[1];
}

Point qld, qru;
int qm, qa, qans;
void kdtree_modify(int l, int r) {
    int i = l + r >> 1;
    if (l > r || !(check(node[i].ld, qru) && check(qld, node[i].ru))) { //空子树、子树与修改无交集
        return;
    }
    if (check(qld, node[i].ld) && check(node[i].ru, qru)) {     //子树被完全覆盖
        node[i].modify(qm, qa);
        return;
    }
    if (check(qld, node[i].p) && check(node[i].p, qru)) {       //子树的根被覆盖
        node[i].val = node[i].val * qm + qa;
    }
    if (node[i].lzm != 1 || node[i].lza != 0) {
        kdtree_pushdown(i);
    }
    if (l < i) {
        kdtree_modify(l, i - 1);
    }
    if (i < r) {
        kdtree_modify(i + 1, r);
    }
    node[i].sum = node[i].val + node[node[i].son[0]].sum + node[node[i].son[1]].sum;
}

void kdtree_query(int l, int r) {
    int i = l + r >> 1;
    if (l > r || !(check(node[i].ld, qru) && check(qld, node[i].ru))) { //空子树、子树与查询无交集
        return;
    }
    // printf("l=%d,r=%d,i=%d, p=(%d,%d), val=%d,sum=%d,lzm=%d,lza=%d\n",
    //     l, r, i,
    //     node[i].p.x[0], node[i].p.x[1],
    //     node[i].val, node[i].sum, node[i].lzm, node[i].lza);
    if (check(qld, node[i].ld) && check(node[i].ru, qru)) {     //子树被完全覆盖
        qans += node[i].sum;
        return;
    }
    if (check(qld, node[i].p) && check(node[i].p, qru)) {       //子树的根被覆盖
        qans += node[i].val;
    }
    if (node[i].lzm != 1 || node[i].lza != 0) {
        kdtree_pushdown(i);
    }
    if (l < i) {
        kdtree_query(l, i - 1);
    }
    if (i < r) {
        kdtree_query(i + 1, r);
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i].x[0] = i;
        p[i].x[1] = read_int();
    }
    Root = kdtree_build(1, N, 0);
    while (M --) {
        int op = read_int();
        qld.x[0] = op & 1 ? 1 : read_int();
        qld.x[1] = op & 1 ? read_int() : 1;
        qru.x[0] = op & 1 ? N : read_int();
        qru.x[1] = op & 1 ? read_int() : N;
        qm = op & 2 ? 0 : read_int();
        qa = op & 2 ? 0 : read_int();
        // printf("qld=(%d,%d), qru=(%d,%d)\n", qld.x[0], qld.x[1], qru.x[0], qru.x[1]);
        if (op < 2) {
            kdtree_modify(1, N);
        } else {
            qans = 0;
            kdtree_query(1, N);
            printf("%d\n", qans & 536870911);
        }
    }
    return 0;
}