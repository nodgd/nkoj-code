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

int T, N, M;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int siz[MAX_N], gc, moth[MAX_N], lev[MAX_N];
int disg[20][MAX_N];
vector<int> cntg[MAX_N], cntm[MAX_N];

void dfs_gc(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!moth[v = ey[j]] && v != fa) {
            dfs_gc(v, u, n);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, n - siz[u]);
    if (ms << 1 <= n) gc = u;
}
void dfs_dis(int u, int fa, int d, int* dis, vector<int> &cnt) {
    if (dis) dis[u] = d;
    if (cnt.size() <= d) cnt.resize(d + 1, 0);
    cnt[d] ++;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!moth[v = ey[j]] && v != fa) {
            dfs_dis(v, u, d + 1, dis, cnt);
        }
    }
}
void build_conq(int u, int mo, int n) {
    gc = 0, dfs_gc(u, 0, n);
    if (mo != -1) dfs_dis(u, mo, 1, NULL, cntm[gc]);
    u = gc, moth[u] = mo;
    lev[u] = mo == -1 ? 0 : lev[mo] + 1;
    dfs_dis(u, 0, 0, disg[lev[u]], cntg[u]);
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!moth[v = ey[j]]) {
            int sz = siz[v] < siz[u] ? siz[v] : n - siz[u];
            build_conq(v, u, sz);
        }
    }
}
int query(int u, int d) {
    int res = cntg[u].size() > d ? cntg[u][d] : 0;
    for (int x = u, y; (y = moth[x]) != -1; x = moth[x]) {
        int d1 = d - disg[lev[y]][u];
        if (0 <= d1 && d1 < cntg[y].size()) res += cntg[y][d1];
        if (0 <= d1 && d1 < cntm[x].size()) res -= cntm[x][d1];
    }
    return res;
}

int main() {
    for (T = read_int(); T --; ) {
        N = read_int(), M = read_int();
        for (int i = 1, j = 2; i < N; i ++) {
            int x = read_int(), y = read_int();
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        build_conq(1, -1, N);
        for (int i = 1; i <= M; i ++) {
            int x = read_int(), d = read_int();
            int res = query(x, d);
            printf("%d\n", res);
        }
        for (int i = 1; i <= N; i ++) {
            elast[i] = 0, moth[i] = 0;
            cntg[i].clear(), cntm[i].clear();
        }
    }
    return 0;
}