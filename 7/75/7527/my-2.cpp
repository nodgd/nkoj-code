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

const int MAX_N = 1000000 + 5;

int N, M, ans;
int elast[MAX_N];
struct edge {
    int y, next;
} e[MAX_N << 1];
int dfn[MAX_N], low[MAX_N], dfn_;
int vs[MAX_N], vs_top, es[MAX_N], es_top;

void dfs_tarjan(int u, int jfa) {
    dfn[u] = low[u] = ++ dfn_;
    vs[++ vs_top] = u;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!dfn[v = e[j].y]) {
            es[++ es_top] = j;
            dfs_tarjan(v, j);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {
                int c = 1, s = 0;
                for (int t = 0; t != v; c ++) {
                    t = vs[vs_top --];
                }
                for (int t = 0; t != j; c --, s ^= t >> 1) {
                    t = es[es_top --];
                }
                if (!c) ans ^= s;
            }
        } else if ((j ^ jfa ^ 1) && dfn[v] < dfn[u]) {
            es[++ es_top] = j;
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int(), y = read_int();
        e[j].y = y, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].next = elast[y], elast[y] = j ++;
    }
    dfs_tarjan(1, 0);
    printf("%d\n", ans);
    return 0;
}