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

typedef long long i64;

const int MAX_N = 100000 + 5;
const i64 INF64 = 1e18;

int N, K, T, m;
i64 ans;
int elast[MAX_N], vis[MAX_N], siz[MAX_N], gc;
struct Edge {
    int y, next, s, t;
} e[MAX_N << 1];
int al[MAX_N], ar[MAX_N], b[MAX_N][2];
struct Item {
    int from, tl, tr;
    i64 dis;
} a[MAX_N];

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa && !vis[v]) {
            dfs_find_gc(v, u, n);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, n - siz[u]);
    gc = ms << 1 <= n ? u : gc;
}
void dfs_collect(int u, int fa, int from, int tl, int tr, i64 dis) {
    a[++ m] = (Item) {from, tl, tr, dis};
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa && !vis[v] && e[j].t >= tr - K && e[j].t <= tl + K) {
            dfs_collect(v, u, from, min(tl, e[j].t), max(tr, e[j].t), dis + e[j].s);
        }
    }
}
void BIT_insert(int k) {
    for (int j = a[k].tr; j <= T; j += j & -j) {
        if (a[b[j][0]].dis < a[k].dis) {
            if (a[b[j][0]].from != a[k].from) {
                b[j][1] = b[j][0];
            }
            b[j][0] = k;
        } else if (a[b[j][0]].from != a[k].from && a[b[j][1]].dis < a[k].dis) {
            b[j][1] = k;
        }
    }
}
void BIT_clear(int k) {
    for (int j = a[k].tr; j <= T; j += j & -j) {
        b[j][0] = b[j][1] = 0;
    }
}
i64 BIT_query(int k) {
    i64 res = 0;
    for (int j = min(a[k].tl + K, T); j >= 1; j -= j & -j) {
        if (a[b[j][0]].from != a[k].from) {
            res = max(res, a[b[j][0]].dis);
        } else {
            res = max(res, a[b[j][1]].dis);
        }
    }
    return res + a[k].dis;
}
void solve_center(int u) {
    m = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            dfs_collect(v, u, v, e[j].t, e[j].t, e[j].s);
        }
    }
    i64 ms = 0;
    for (int i = 1; i <= m; i ++) {
        al[i] = ar[i] = i;
        ms = max(ms, a[i].dis);
    }
    if (ms << 1 <= ans) {
        return;
    }
    sort(al + 1, al + 1 + m, [&] (int i, int j) { return a[i].tl < a[j].tl; });
    sort(ar + 1, ar + 1 + m, [&] (int i, int j) { return a[i].tr < a[j].tr; });
    a[0].dis = -1e18;
    for (int i = m, j = m; i >= 1; i --) {
        for (; j >= 1 && a[ar[i]].tr - K <= a[al[j]].tl; j --) {
            BIT_insert(al[j]);
        }
        i64 res = BIT_query(ar[i]);
        ans = ans < res ? res : ans;
    }
    for (int j = 1; j <= m; j ++) {
        BIT_clear(al[j]);
    }
}
void solve_conq(int u, int n) {
    dfs_find_gc(u, 0, n);
    vis[u = gc] = 1;
    solve_center(u);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            solve_conq(v, siz[v] < siz[u] ? siz[v] : n - siz[u]);
        }
    }
}

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int s = read_int();
        int t = read_int();
        T = T < t ? t : T;
        e[j].y = y;
        e[j].s = s;
        e[j].t = t;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].s = s;
        e[j].t = t;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    solve_conq(1, N);
    printf("%lld\n", ans);
    return 0;
}