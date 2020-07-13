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

const int MAX_N = 10000 + 5;
const int MAX_M = 50000 + 5;

int N, M, SCC;
int elast[MAX_N];
int dfn[MAX_N], low[MAX_N], dfn_, ins[MAX_N];
int gro[MAX_N], siz[MAX_N], f[MAX_N];
stack<int> s;
struct Edge {
    int x, y, next;
} e[MAX_M];

void dfs_tarjan(int u) {
    dfn[u] = low[u] = ++ dfn_;
    ins[u] = 1;
    s.push(u);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!dfn[v]) {
            dfs_tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (ins[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] == dfn[u]) {
        int v = -1;
        siz[++ SCC] = s.size();
        while (s.size() && u != v) {
            v = s.top();
            gro[v] = SCC;
            ins[v] = 0;
            s.pop();
        }
        siz[SCC] -= s.size();
    }
}

int bfs(int st) {
    int res = siz[st];
    queue<int> q;
    q.push(st);
    dfn[st] = -st;
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dfn[v] != -st) {
                res += siz[v];
                dfn[v] = -st;
                q.push(v);
            }
        }
    }
    return res;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int();
        e[i].y = read_int();
        e[i].next = elast[e[i].x];
        elast[e[i].x] = i;
    }
    for (int i = 1; i <= N; i ++) {
        if (!dfn[i]) {
            dfs_tarjan(i);
        }
    }
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
    }
    set<int> es;
    for (int i = 1; i <= M; i ++) {
        e[i].x = gro[e[i].x];
        e[i].y = gro[e[i].y];
        swap(e[i].x, e[i].y);
        if (e[i].x != e[i].y && !es.count(e[i].x << 16 | e[i].y)) {
            es.insert(e[i].x << 16 | e[i].y);
            e[i].next = elast[e[i].x];
            elast[e[i].x] = i;
        }
    }
    if (bfs(1) == N) {
        printf("%d\n", siz[1]);
    } else {
        printf("0\n");
    }
    return 0;
}