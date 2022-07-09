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

const int MAX_N = 300000 + 5;
const int MAX_M = 500000 + 5;
const int MAX_E = 800000 + 5;

int N, M, K, E, E_;
int qx[MAX_M], qy[MAX_M];
int elast[MAX_N], elast_[MAX_N], ey[MAX_E], enext[MAX_E];
int dfn[MAX_N], low[MAX_N], dfn_, ins[MAX_N], gro[MAX_N];
int s[MAX_N], s_top, S, siz[MAX_N];

void add_edge(int x, int y) {
    E ++, ey[E] = y, enext[E] = elast[x], elast[x] = E;
}
void dfs_tarjan(int u) {
    dfn[u] = low[u] = ++ dfn_;
    s[++ s_top] = u, ins[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (ins[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] == dfn[u]) {
        for (S ++; s_top; ) {
            int v = s[s_top --];
            ins[v] = 0;
            gro[v] = S;
            siz[S] ++;
            if (v == u) break;
        }
    }
}
bool check(int m) {
    E = E_, dfn_ = S = 0;
    for (int i = 1; i <= N; i ++) {
        elast[i] = elast_[i];
        dfn[i] = low[i] = siz[i] = 0;
    }
    for (int i = 1; i <= m; i ++) {
        add_edge(qx[i], qy[i]);
    }
    dfs_tarjan(1);
    for (int i = 1; i <= K; i ++) {
        if (siz[gro[i]] > 1) {
            return 1;
        }
    }
    return 0;
}

int main() {
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i < K; i ++) {
        add_edge(i, i + 1);
    }
    E_ = E;
    for (int i = 1; i <= N; i ++) {
        elast_[i] = elast[i];
    }

    int l = 1, r = M + 1;
    for (int i = 1; i <= M; i ++) {
        qx[i] = read_int() + 1;
        qy[i] = read_int() + 1;
        if (qx[i] == qy[i] && qx[i] <= K) {
            r = min(r, i);
        }
    }
    while (l < r) {
        int m = l + r >> 1;
        if (check(m)) {
            r = m;
        } else {
            l = m + 1;
        }
    }
    printf("%d\n", l - 1);
    return 0;
}