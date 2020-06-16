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

const int MAX_N = 150000 + 5;

int N, Q, A0, A;
i64 lastans;
int a[MAX_N], ar[MAX_N];
int elast[MAX_N], vis[MAX_N], vis_, siz[MAX_N], gc;
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
int moth[MAX_N], sis[MAX_N], dau[MAX_N];
int cnt[MAX_N], level[MAX_N], dis[20][MAX_N];
int ver_[MAX_N * 20], *verh = ver_, *ver[MAX_N];
i64 sum_[MAX_N * 40], *sumh = sum_, *suma[MAX_N], *sumb[MAX_N];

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
void dfs_init_dis(int u, int fa, int d[]) {
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa && !vis[v]) {
            d[v] = d[u] + e[j].z;
            dfs_init_dis(v, u, d);
        }
    }
}
bool cmp_by_a(int u, int v) {
    return a[u] < a[v];
}
void dis_prefix_sum(int n, int d[], int v[], i64 s[]) {
    for (int i = 1; i <= n; i ++) {
        s[i] = s[i - 1] + d[v[i]];
    }
}
int build_conq(int u, int n, int lev) {
    dfs_find_gc(u, 0, n);
    vis[u = gc] = ++ vis_;
    level[u] = lev;
    cnt[u] = n;
    dfs_init_dis(u, 0, dis[lev]);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            v = build_conq(v, siz[v] < siz[u] ? siz[v] : n - siz[u], lev + 1);
            moth[v] = u;
            sis[v] = dau[u];
            dau[u] = v;
        }
    }
    ver[u] = verh, verh += n + 1;
    ver[u][1] = u;
    for (int v = dau[u], i = 1; v; v = sis[v]) {
        for (int j = 1; j <= cnt[v]; j ++) {
            ver[u][++ i] = ver[v][j];
        }
    }
    sort(ver[u] + 1, ver[u] + 1 + n, cmp_by_a);
    suma[u] = sumh, sumh += n + 1;
    dis_prefix_sum(n, dis[lev], ver[u], suma[u]);
    if (lev) {
        sumb[u] = sumh, sumh += n + 1;
        dis_prefix_sum(n, dis[lev - 1], ver[u], sumb[u]);
    }
    return u;
}

pair<i64, int> query_one(int n, int v[], i64 s[], int ql, int qr) {
    if (qr < a[v[1]] || a[v[n]] < ql) {
        return make_pair(0ll, 0);
    }
    int l = 1, r = n;
    while (l < r) {
        int mid = l + r >> 1;
        if (a[v[mid]] < ql) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    int il = l;
    l = 1, r = n;
    while (l < r) {
        int mid = l + r + 1 >> 1;
        if (a[v[mid]] > qr) {
            r = mid - 1;
        } else {
            l = mid;
        }
    }
    int ir = l;
    return make_pair(s[ir] - s[il - 1], ir - il + 1);
}
i64 query(int u, int ql, int qr) {
    if (ql > qr) {
        return 0;
    }
    i64 res = query_one(cnt[u], ver[u], suma[u], ql, qr).first;
    int u0 = u;
    for (int v = moth[u]; v; u = v, v = moth[v]) {
        pair<i64, int> ta = query_one(cnt[v], ver[v], suma[v], ql, qr);
        pair<i64, int> tb = query_one(cnt[u], ver[u], sumb[u], ql, qr);
        res += ta.first - tb.first + 1ll * (ta.second - tb.second) * dis[level[v]][u0];
    }
    return res;
}

int main() {
    N = read_int();
    Q = read_int();
    A0 = read_int();
    for (int i = 1; i <= N; i ++) {
        ar[i] = a[i] = read_int();
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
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
    gc = build_conq(1, N, 0);
    while (Q --) {
        int u = read_int();
        int l = read_int();
        int r = read_int();
        l = (l + lastans) % A0;
        r = (r + lastans) % A0;
        swap(l, l > r ? r : l);
        l = lower_bound(ar + 1, ar + 1 + A, l) - ar;
        r = upper_bound(ar + 1, ar + 1 + A, r) - ar - 1;
        lastans = query(u, l, r);
        printf("%lld\n", lastans);
    }
    return 0;
}