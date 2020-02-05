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

const int MAX_N = 5000 + 5;
const int MAX_M = 20000 + 5;

int N, M;
int ey[MAX_M], enext[MAX_M], elast[MAX_N];
int dfn[MAX_N], low[MAX_N], dfn_, s[MAX_N], s_top;
int G, group[MAX_N], du[MAX_N], Leaf;

void dfs_tarjan(int u, int jfa) {
    dfn[u] = ++ dfn_;
    low[u] = dfn_;
    s[++ s_top] = u;
    for (int j = elast[u]; j; j = enext[j]) {
        if (j ^ jfa ^ 1) {
            int v = ey[j];
            if (!dfn[v]) {
                dfs_tarjan(v, j);
                low[u] = min(low[u], low[v]);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }
    if (dfn[u] == low[u]) {
        G ++;
        int v;
        do {
            v = s[s_top --];
            group[v] = G;
        } while (s_top > 0 && v != u);
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_tarjan(1, 0);
    printf("%d\n", G - 1);
    for (int i = 1, j = 2; i <= M; i ++, j += 2) {
        int x = group[ey[j]];
        int y = group[ey[j + 1]];
        if (x != y) {
            du[x] ++;
            du[y] ++;
        }
    }
    for (int i = 1; i <= G; i ++) {
        Leaf += du[i] == 1;
    }
    printf("%d\n", Leaf + 1 >> 1);
    return 0;
}