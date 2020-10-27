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
const int MAX_Q = 100000 + 5;
const int Bs = 191;

int N, M;
int a[MAX_N], elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int fath[MAX_N], depth[MAX_N], dfn[MAX_N], dfn_;
int fh[MAX_N], st[MAX_N], st_top, Bn, bel[MAX_N];
int qi[MAX_Q];
struct Query {
    int u, v, a, b, ans;
} q[MAX_Q];
struct DataStructure {
    int u, v, ans, cnt[MAX_N];
    DataStructure() {
        u = v = ans = cnt[a[1]] = 1;
    }
    void move_to(int &x, int y) {
        
    }
} ds;

void dfs_init(int u, int fa) {
    fath[u] = fa;
    depth[u] = depth[fa] + 1;
    dfn[u] = ++ dfn_;
    fh[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_init(v, u);
            if (fh[v] < Bs) {
                fh[u] = max(fh[u], fh[v] + 1);
            }
        }
    }
}
void dfs_block(int u, int fa) {
    if (fh[u] == Bs || u == 1) {
        bel[u] = ++ Bn;
    } else {
        bel[u] = bel[fath[u]];
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_block(v, u);
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1, j = 1; i <= N; i ++) {
        int x = read_int();
        int y = read_int();
        if (x != y) {
            e[j].y = y;
            e[j].next = elast[x];
            elast[x] = j ++;
            e[j].y = x;
            e[j].next = elast[y];
            elast[y] = j ++;
        }
    }
    dfs_init(1, 0);
    dfs_block(1, 0);
    for (int i = 1; i <= Q; i ++) {
        q[i].u = read_int();
        q[i].v = read_int();
        q[i].a = read_int();
        q[i].b = read_int();
        if (dfn[q[i].u] > dfn[q[i].v]) {
            swap(q[i].u, q[i].v);
        }
        qi[i] = i;
    }
    sort(qi + 1, qi + 1 + Q, [&] (int i, int j) {
        return bel[q[i].u] < bel[q[j].u] || bel[q[i].u] == bel[q[j].u] && dfn[q[i].v] < dfn[q[j].v];
    });
    for (int ii = 1; ii <= Q; ii ++) {
        int i = qi[ii];
        ds.move_to(ds.u, q[i].u);
        ds.move_to(ds.v, q[i].v);
        q[i].ans = ds.query(q[i].a, q[i].b);
    }



}