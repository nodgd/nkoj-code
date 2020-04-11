#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int64() {
    i64 x = 0;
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

const int MAX_N = 300000 + 5;

int N, M;
struct City {
    i64 h, v;
    int op, son, bro, depth;
    int ans, root;
} c[MAX_N];
struct LeftistNode {
    i64 val;
    i64 lazy_mul, lazy_add;
    int dis, ls, rs, ans;
} node[MAX_N];

inline void pushdown(int i) {
    i64 lzm = node[i].lazy_mul;
    i64 lza = node[i].lazy_add;
    if (lzm != 1 || lza) {
        node[i].lazy_mul = 1;
        node[i].lazy_add = 0;
        int j;
        if (j = node[i].ls) {
            node[j].val = node[j].val * lzm + lza;
            node[j].lazy_add = node[j].lazy_add * lzm + lza;
            node[j].lazy_mul *= lzm;
        }
        if (j = node[i].rs) {
            node[j].val = node[j].val * lzm + lza;
            node[j].lazy_add = node[j].lazy_add * lzm + lza;
            node[j].lazy_mul *= lzm;
        }
    }
}

int merge(int i, int j) {
    if (!i || !j) {
        return i + j;
    }
    if (node[i].val > node[j].val) {
        swap(i, j);
    }
    pushdown(i);
    node[i].rs = merge(node[i].rs, j);
    if (node[node[i].ls].dis < node[node[i].rs].dis) {
        swap(node[i].ls, node[i].rs);
    }
    node[i].dis = node[node[i].rs].dis + 1;
    return i;
}

void dfs_solve(int u) {
    int r = c[u].root;
    for (int v = c[u].son; v; v = c[v].bro) {
        dfs_solve(v);
        r = merge(r, c[v].root);
    }
    int ans = 0;
    while (r && node[r].val < c[u].h) {
        ans ++;
        node[r].ans -= c[u].depth;
        pushdown(r);
        r = merge(node[r].ls, node[r].rs);
    }
    if (r) {
        i64 v = c[u].v;
        if (c[u].op == 0) {
            node[r].val += v;
            node[r].lazy_add += v;
        } else {
            node[r].val *= v;
            node[r].lazy_add *= v;
            node[r].lazy_mul *= v;
        }
    }
    c[u].ans = ans;
    c[u].root = r;
}

int main() {
    N = read_int64();
    M = read_int64();
    for (int i = 1; i <= N; i ++) {
        c[i].h = read_int64();
    }
    c[1].depth = 1;
    for (int i = 2; i <= N; i ++) {
        int fa = read_int64();
        c[i].bro = c[fa].son;
        c[fa].son = i;
        c[i].depth = c[fa].depth + 1;
        c[i].op = read_int64();
        c[i].v = read_int64();
    }
    for (int i = 1; i <= M; i ++) {
        node[i].val = read_int64();
        node[i].lazy_mul = 1;
        node[i].dis = 1;
        int u = read_int64();
        node[i].ans = c[u].depth;
        c[u].root = merge(c[u].root, i);
    }
    dfs_solve(1);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", c[i].ans);
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d\n", node[i].ans);
    }
    return 0;
}

