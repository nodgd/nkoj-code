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

typedef double f64;

const int MAX_N = 200000 + 5;

int N;
int w[MAX_N], elast[MAX_N];
int vis[MAX_N], siz[MAX_N], gc, ans_city;
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
f64 ans, now_ans, now_dans, dans[MAX_N];

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_find_gc(v, u, n);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, n - siz[u]);
    gc = ms << 1 <= n ? u : gc;
}
void dfs_collect(int u, int fa, f64 dis) {
    f64 tmp = sqrt(dis) * w[u];
    now_ans += tmp * dis;
    now_dans += tmp;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_collect(v, u, dis + e[j].z);
        }
    }
}
void solve_conq(int u, int n) {
    dfs_find_gc(u, 0, n);
    vis[u = gc] = 1;
    now_ans = 0;
    f64 sum_dans = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        now_dans = 0;
        dfs_collect(v, u, e[j].z);
        dans[v] = now_dans;
        sum_dans += now_dans;
    }
    if (ans > now_ans) {
        ans = now_ans;
        ans_city = u;
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && sum_dans - 2 * dans[v] < 0) {
            solve_conq(v, siz[v] < siz[u] ? siz[v] : n - siz[u]);
            return;
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        w[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        e[j].y = y;
        e[j].z = z;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].z = z;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    ans = 1e100;
    solve_conq(1, N);
    printf("%d %.10lf\n", ans_city, ans);
    return 0;
}