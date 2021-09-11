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
const int MAX_N = 1000000 + 5;

int N;
int E, elast[MAX_N], ee[3];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
int vis[MAX_N], fath[MAX_N], fathz[MAX_N];
int n, p[MAX_N << 1], pz[MAX_N];
i64 cd, pd[MAX_N << 1];
int q[MAX_N], qh, qt;
i64 ans, f[MAX_N];

int get_fath(int u) {
    return fath[u] == u ? u : fath[u] = get_fath(fath[u]);
}
void add_edge(int x, int y, int z) {
    e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E ++;
    e[E].y = x, e[E].z = z, e[E].next = elast[y], elast[y] = E ++;
}
void dfs_init(int u) {
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fath[u]) {
            fath[v] = u;
            fathz[v] = e[j].z;
            dfs_init(v);
        }
    }
}
void dp(int u) {
    vis[u] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!vis[v = e[j].y]) {
            dp(v);
            ans = max(ans, f[u] + f[v] + e[j].z);
            f[u] = max(f[u], f[v] + e[j].z);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    E = 2;
    for (int i = 1; i <= N; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        if (get_fath(x) != get_fath(y)) {
            fath[get_fath(x)] = get_fath(y);
            add_edge(x, y, z);
        } else {
            ee[0] = x, ee[1] = y, ee[2] = z;
        }
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = 0;
    }
    dfs_init(ee[0]);
    for (int u = ee[1]; u; u = fath[u]) {
        p[n] = u, pz[n] = fathz[u], n ++;
    }
    pz[n - 1] = ee[2];
    for (int i = 0; i < n; i ++) {
        pd[i + 1] = pd[i] + pz[i];
    }
    cd = pd[n];
    for (int i = 0; i < n; i ++) {
        vis[p[i]] = 2;
        p[i + n] = p[i];
        pz[i + n] = pz[i];
        pd[i + n] = pd[i] + cd;
    }
    for (int i = 0; i < n; i ++) {
        dp(p[i]);
    }
    for (int i = 0; i < n + n; i ++) {
        for (; qh != qt && pd[i] - pd[q[qh]] << 1 > cd; qh ++);
        if (qh != qt) ans = max(ans, f[p[i]] + pd[i] + f[p[q[qh]]] - pd[q[qh]]);
        for (; qh != qt && f[p[q[qt - 1]]] - pd[q[qt - 1]] < f[p[i]] - pd[i]; qt --);
        q[qt ++] = i;
    }
    printf("%lld\n", ans + 1);
    return 0;
}