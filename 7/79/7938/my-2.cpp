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
const int MAX_SEG = 1 << 18 | 5;

int N;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], son[MAX_N], dfn[MAX_N][2], dfn_, id[MAX_N];
i64 ans[MAX_N], Ans;
struct Node {
    int l, r;
    i64 s;
    void modify() {
        l ^= 1, r ^= 1, s ^= 1;
    }
} node[MAX_SEG];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc) {
    dfn[u][0] = ++ dfn_, id[dfn_] = u;
    if (son[u]) dfs_tcp_2(son[u], anc);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_;
}

#define mid (l + r >> 1)
void segment_update(int i, int l, int r) {
    Node &c = node[i], &a = node[i << 1], &b = node[i << 1 | 1];
    c.l = a.l < mid - l + 1 ? a.l : a.l + b.l;
    c.r = b.r < r - mid ? b.r : b.r + a.r;
    c.s = a.s + b.s;
    c.s -= a.r * (a.r + 1ll) >> 1;
    c.s -= b.l * (b.l + 1ll) >> 1;
    c.s += (a.r + b.l) * (a.r + b.l + 1ll) >> 1;
}
void segment_modify(int i, int l, int r, int mp) {
    if (l == r) return node[i].modify();
    mp <= mid ? 
    segment_modify(i << 1, l, mid, mp) :
    segment_modify(i << 1 | 1, mid + 1, r, mp);
    segment_update(i, l, r);
}

void dfs_solve(int u, int kp, int ty) {
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs_solve(v, 0, ty);
        }
    }
    if (son[u]) dfs_solve(son[u], 1, ty);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            int pl = dfn[v][0], pr = dfn[v][1];
            for (int p = pl; p <= pr; p ++) {
                segment_modify(1, 1, N, id[p]);
            }
        }
    }
    segment_modify(1, 1, N, u);
    ans[u] += node[1].s;
    if (kp) return;
    int pl = dfn[u][0], pr = dfn[u][1];
    for (int p = pl; p <= pr; p ++) {
        segment_modify(1, 1, N, id[p]);
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    dfs_solve(1, 1, 0);
    dfs_solve(1, 1, 1);
    for (int i = 2; i <= N; i ++) {
        Ans += (N * (N + 1ll) >> 1) - ans[i];
    }
    printf("%lld\n", Ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}