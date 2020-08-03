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

const int MAX_N = 200000 + 5;
const int MAX_M = 1000000 + 5;
const int INF32 = 1e9;

int N, M;
int dfn[MAX_N], low[MAX_N], dfn_, gro[MAX_N], SCC;
int s[MAX_N], s_top, ins[MAX_N];
int elast[MAX_N], dis[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_M];

void dfs_tarjan(int u) {
    dfn[u] = low[u] = ++ dfn_;
    s[s_top ++] = u;
    ins[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!dfn[v]) {
            dfs_tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (ins[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        dis[++ SCC] = INF32;
        int v = 0, i = s_top;
        do {
            v = s[-- s_top];
            gro[v] = SCC;
            ins[v] = 0;
        } while (v != u);
        while (-- i >= s_top) {
            v = s[i];
            if (v == N) {
                dis[SCC] = 0;
            } else {
                for (int j = elast[v]; j; j = e[j].next) {
                    int gt = gro[e[j].y];
                    if (gt != SCC && dis[SCC] > dis[gt] + e[j].z) {
                        dis[SCC] = dis[gt] + e[j].z;
                    }
                }
            }
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        e[i].y = read_int();
        e[i].z = read_int();
        e[i].next = elast[x];
        elast[x] = i;
    }
    dfs_tarjan(1);
    printf("%d\n", dis[gro[1]]);
    return 0;
}