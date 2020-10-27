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
const int MAX_M = 500000 + 5;

int N, M, L;
struct Edge {
    int x, y, z, id;
    inline bool operator < (const Edge &e) const {
        return z < e.z;
    }
} e[MAX_M];
int fath[MAX_N], siz[MAX_N];
int E, elast[MAX_N];
struct EdgeDFS {
    int y, id, next;
} ed[MAX_M << 1];
char ans[MAX_M];

int get_fath(int u) {
    return u == fath[u] ? u : fath[u] = get_fath(fath[u]);
}
inline void add_edge(int x, int y, int id) {
    ed[++ E].y = y;
    ed[E].id = id;
    ed[E].next = elast[x];
    elast[x] = E;
}
void dfs(int u) {
    fath[u] = 0;
    siz[u] = 0;
    for (int j = elast[u]; j; j = ed[j].next) {
        int v = ed[j].y;
        if (fath[v]) {
            dfs(v);
            if (~siz[v] & 1) {
                ans[ed[j].id] = '1';
                siz[u] ++;
            }
        }
    }
}

int main() {
    N = read_int();
    if (N & 1) {
        printf("-1\n");
        return 0;
    }
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int();
        e[i].y = read_int();
        assert(e[i].x != e[i].y);
        e[i].z = read_int();
        e[i].id = i;
        ans[i] = '0';
    }
    sort(e + 1, e + 1 + M);
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
        siz[i] = 1;
    }
    int n = 0;
    for (int i = 1; i <= M; i ++) {
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (x != y) {
            L = e[i].z;
            fath[x] = y;
            n -= siz[x] & 1 ? 0 : siz[x];
            n -= siz[y] & 1 ? 0 : siz[y];
            siz[y] += siz[x];
            n += siz[y] & 1 ? 0 : siz[y];
            add_edge(e[i].x, e[i].y, e[i].id);
            add_edge(e[i].y, e[i].x, e[i].id);
            if (n == N) {
                break;
            }
        }
    }
    if (n < N) {
        printf("-1\n");
        return 0;
    }
    for (int i = 1; i <= N; i ++) {
        if (fath[i]) {
            dfs(i);
            if (~siz[i] & 1) {
                fprintf(stderr, "i=%d, error\n", i);
            }
        }
    }
    printf("%d\n", L);
    printf("%s\n", ans + 1);
    fprintf(stderr, "clock=%d\n", (int) clock());
    return 0;
}