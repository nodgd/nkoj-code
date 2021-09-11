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

int N;
int E, elast[MAX_N], ee[3];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
int fath[MAX_N], fathz[MAX_N], vis[MAX_N];
int n, p[MAX_N], pz[MAX_N], q[MAX_N], qh, qt;
i64 cd, pd[MAX_N], ans0, ans;
i64 f[MAX_N], fl[MAX_N], fr[MAX_N], ffl[MAX_N], ffr[MAX_N];

int get_fath(int u) {
    return fath[u] ? fath[u] = get_fath(fath[u]) : u;
}
void add_edge(int x, int y, int z) {
    e[++ E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E;
    e[++ E].y = x, e[E].z = z, e[E].next = elast[y], elast[y] = E;
}
void dfs_init(int u) {
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fath[u]) {
            fath[v] = u, fathz[v] = e[j].z;
            dfs_init(v);
        }
    }
}
void dp(int u) {
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!vis[v = e[j].y]) {
            vis[v] = 2;
            dp(v);
            ans0 = max(ans0, f[u] + f[v] + e[j].z);
            f[u] = max(f[u], f[v] + e[j].z);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        if (get_fath(x) != get_fath(y)) {
            fath[get_fath(x)] = get_fath(y);
            add_edge(x, y, z);
        } else {
            ee[0] = x, ee[1] = y, ee[2] = z;
        }
    }
    fath[ee[0]] = 0;
    dfs_init(ee[0]);
    for (int u = ee[1]; u; u = fath[u]) {
        vis[u] = 1;
        n ++;
        p[n] = u;
        pz[n] = fathz[u];
        pd[n + 1] = pd[n] + pz[n];
    }
    cd = pd[n] + ee[2];
    for (int i = 1; i <= n; i ++) {
        dp(p[i]);
    }
    qh = qt = 0;
    for (int i = 1; i <= n; i ++) {
        fl[i] = max(fl[i - 1], f[p[i]] + pd[i]);
        if (qh != qt) ffl[i] = f[p[i]] + pd[i] + f[p[q[qh]]] - pd[q[qh]];
        ffl[i] = max(ffl[i - 1], ffl[i]);
        for (; qh != qt && f[p[q[qt - 1]]] - pd[q[qt - 1]] < f[p[i]] - pd[i]; qt --);
        q[qt ++] = i;
    }
    qh = qt = 0;
    for (int i = n; i >= 1; i --) {
        fr[i] = max(fr[i + 1], f[p[i]] + cd - pd[i]);
        if (qh != qt) ffr[i] = f[p[i]] - pd[i] + f[p[q[qh]]] + pd[q[qh]];
        ffr[i] = max(ffr[i + 1], ffr[i]);
        for (; qh != qt && f[p[q[qt - 1]]] + pd[q[qt - 1]] < f[p[i]] + pd[i]; qt --);
        q[qt ++] = i;
    }
    ans = ffl[n];
    for (int i = 1; i < n; i ++) {
        i64 t = cd - pz[i];
        t = max(t, ffl[i]);
        t = max(t, ffr[i + 1]);
        t = max(t, fl[i] + fr[i + 1]);
        ans = min(ans, t);
    }
    ans = max(ans, ans0);
    printf("%.1lf\n", ans * 0.5);
    return 0;
}