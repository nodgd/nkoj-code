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

const int MAX_N = 200000 + 5;
const int INF32 = 999999999;

int N, Q, D;
struct Point {
    int x[2], id;
    bool operator <(const Point &p) const {
        return x[D] < p.x[D] || x[D] == p.x[D] && id < p.id;
    }
    bool operator == (const Point &p) const {
        return id == p.id;
    }
} p[MAX_N];

struct Operation {
    int type;
    Point p;
} op[MAX_N];

int Root;
struct KDTreeNode {
    Point p, ld, ru;
    char d, flag;
} node[MAX_N];

#define umin(a, b) (a = a > b ? b : a)
#define umax(a, b) (a = a < b ? b : a)
inline int max(int a, int b, int c) {
    return a > b ? a > c ? a : c : b > c ? b : c;
}

void update_range(KDTreeNode &a, const KDTreeNode &b) {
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
    node[i].flag = 1;
    if (l < i) {
        int ls = kdtree_build(l, i - 1, d ^ 1);
        update_range(node[i], node[ls]);
    }
    if (i < r) {
        int rs = kdtree_build(i + 1, r, d ^ 1);
        update_range(node[i], node[rs]);
    }
    return i;
}

Point q;
int qans;
void kdtree_erase(int l, int r) {
    int i = l + r >> 1;
    int d = node[i].d;
    if (node[i].p == q) {
        node[i].flag = 0;
        return;
    }
    if (q.x[d] < node[i].p.x[d] || q.x[d] == node[i].p.x[d] && q.id < node[i].p.id) {
        kdtree_erase(l, i - 1);
    } else {
        kdtree_erase(i + 1, r);
    }
}

int get_dis(const Point &a, const Point &b) {
    int dx = a.x[0] - b.x[0];
    int dy = a.x[1] - b.x[1];
    return abs(dx) + abs(dy);
}
int get_min_dis(const KDTreeNode &a, const Point &b) {
    int dx = max(b.x[0] - a.ru.x[0], a.ld.x[0] - b.x[0], 0);
    int dy = max(b.x[1] - a.ru.x[1], a.ld.x[1] - b.x[1], 0);
    return abs(dx) + abs(dy);
}
int get_max_dis(const KDTreeNode &a, const Point &b) {
    int dx = max(b.x[0] - a.ld.x[0], a.ru.x[0] - b.x[0]);
    int dy = max(b.x[1] - a.ld.x[1], a.ru.x[1] - b.x[1]);
    return abs(dx) + abs(dy);
}

void kdtree_query_min(int l, int r) {
    int i = l + r >> 1;
    if (l > r || get_min_dis(node[i], q) >= qans) {
        return;
    }
    if (node[i].flag) {
        int dis = get_dis(node[i].p, q);
        qans = qans > dis ? dis : qans;
    }
    int d = node[i].d;
    if (q.x[d] < node[i].p.x[d]) {
        kdtree_query_min(l, i - 1);
        kdtree_query_min(i + 1, r);
    } else {
        kdtree_query_min(i + 1, r);
        kdtree_query_min(l, i - 1);
    }
}

void kdtree_query_max(int l, int r) {
    int i = l + r >> 1;
    if (l > r || get_max_dis(node[i], q) <= qans) {
        return;
    }
    if (node[i].flag) {
        int dis = get_dis(node[i].p, q);
        qans = qans < dis ? dis : qans;
    }
    int d = node[i].d;
    if (q.x[d] < node[i].p.x[d]) {
        kdtree_query_max(i + 1, r);
        kdtree_query_max(l, i - 1);
    } else {
        kdtree_query_max(l, i - 1);
        kdtree_query_max(i + 1, r);
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i].x[0] = read_int();
        p[i].x[1] = read_int();
        p[i].id = i;
    }
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        op[i].type = read_int();
        op[i].p.x[0] = read_int();
        op[i].p.x[1] = read_int();
        op[i].p.id = N + i;
        if (op[i].type == 0) {
            p[++ N] = op[i].p;
        }
    }
    Root = kdtree_build(1, N, 0);
    stack<int> ans;
    for (int i = Q; i >= 1; i --) {
        q = op[i].p;
        if (op[i].type == 0) {
            kdtree_erase(1, N);
        } else if (op[i].type == 1) {
            qans = INF32;
            kdtree_query_min(1, N);
            ans.push(qans);
        } else {
            qans = 0;
            kdtree_query_max(1, N);
            ans.push(qans);
        }
    }
    for (; ans.size(); ans.pop()) {
        printf("%d\n", ans.top());
    }
    return 0;
}