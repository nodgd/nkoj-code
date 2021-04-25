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

int N, M, Root;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int qx[MAX_N], ql[MAX_N], qr[MAX_N], qnext[MAX_N], qlast[MAX_N], qans[MAX_N];
int siz[MAX_N], dfn[MAX_N], dfn_, id[MAX_N], c[MAX_N];

void dfs_init(int u, int fa) {
    siz[u] = 1, dfn[u] = ++ dfn_, id[dfn_] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
            siz[u] += siz[v];
        }
    }
}
void dfs_solve(int u, int fa, int keep) {
    int son = 0;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            son = siz[son] < siz[v] ? v : son;
        }
    }
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa && v != son) {
            dfs_solve(v, u, 0);
        }
    }
    if (son) dfs_solve(son, u, 1);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa && v != son) {
            for (int k = dfn[v], kr = dfn[v] + siz[v]; k <= kr; k ++) {
                for (int i = id[k]; i <= N; i += i & -i) c[i] ++;
            }
        }
    }
    for (int i = u; i <= N; i += i & -i) c[i] ++;
    for (int j = qlast[u]; j; j = qnext[j]) {
        int cnt = 0;
        for (int i = qr[j]; i >= 1; i -= i & -i) cnt += c[i];
        for (int i = ql[j] - 1; i >= 1; i -= i & -i) cnt -= c[i];
        qans[j] = cnt * (cnt - 1) >> 1;
    }
    if (keep) return;
    for (int k = dfn[u], kr = dfn[u] + siz[u]; k < kr; k ++) {
        for (int i = id[k]; i <= N; i += i & -i) c[i] --;
    }
}

int main() {
    N = read_int(), M = read_int(), Root = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_init(Root, 0);
    for (int i = 1; i <= M; i ++) {
        qx[i] = read_int(), ql[i] = read_int(), qr[i] = read_int();
        qnext[i] = qlast[qx[i]], qlast[qx[i]] = i;
    }
    dfs_solve(Root, 0, 1);
    for (int i = 1; i <= M; i ++) {
        printf("%d\n", qans[i]);
    }
    return 0;
}