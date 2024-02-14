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
const int MAX_M = 300000 + 5;

int N, M;
struct Edge {
    int y, d, next;
} e[MAX_M << 1];
int elast[MAX_N], dfn[MAX_N], low[MAX_N], dfn_;
int fath[MAX_N], pfa[MAX_N], pson[MAX_N];
struct EdgeAnc {
    int dfn, id, pson;
    bool operator < (const EdgeAnc &t) const {
        return dfn < t.dfn || dfn == t.dfn && id < t.id;
    }
};
vector<EdgeAnc> eanc;

void dfs_tarjan(int u) {
    int flag = u == 1;
    dfn[u] = low[u] = ++ dfn_;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!dfn[v = e[j].y]) {
            fath[v] = u, pfa[v] = pson[u] = j;
            dfs_tarjan(v);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u] && flag -- <= 0) {
                printf("-1\n");
                fprintf(stderr, "clock=%d\n", clock());
                exit(0);
            }
        } else if ((j ^ pfa[u] ^ 1) && dfn[v] < dfn[u]) {
            eanc.push_back((EdgeAnc){dfn[v], j, pson[v]});
            low[u] = min(low[u], dfn[v]);
        }
    }
}

int main() {
    N = read_int(), M = read_int();
    e[0].y = N, e[1].y = 1, e[1].next = elast[N], elast[N] = 1;
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int(), y = read_int();
        e[j].y = y, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].next = elast[y], elast[y] = j ++;
    }
    dfs_tarjan(1);
    sort(eanc.begin(), eanc.end());
    for (auto ei: eanc) {
        int d = ei.id == 1 ? 2 : e[ei.pson].d ^ 1;
        e[ei.id].d = d, e[ei.id ^ 1].d = d ^ 1;
        for (int x = e[ei.id ^ 1].y; x != 1 && !e[pfa[x]].d; x = fath[x]) {
            e[pfa[x]].d = d, e[pfa[x] ^ 1].d = d ^ 1;
        }
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d\n", e[i << 1].d - 2);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}