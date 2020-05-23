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

int N, L, M;
int a[MAX_N], A, ar[MAX_N];
int elast[MAX_N], vis[MAX_N], vis_, size[MAX_N], gc;
int gcs[MAX_N], G, f0[MAX_N], f1[MAX_N], D0, D1;
struct Edge {
    int y, next;
} e[MAX_N << 1];

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    size[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_find_gc(v, u, n);
            size[u] += size[v];
            ms = max(ms, size[v]);
        }
    }
    ms = max(ms, n - size[u]);
    gc = ms << 1 <= n ? u : gc;
}
void conq_build(int u, int n) {
    if (n <= L) {
        return;
    }
    gc = 0, dfs_find_gc(u, 0, n);
    gcs[++ G] = gc;
    vis[u = gc] = ++ vis_;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            conq_build(v, size[v] < size[u] ? size[v] : n - size[u]);
        }
    }
}

void dfs_collect(int u, int fa, int d, int c) {
    c += a[u] >= M;
    f1[d] = max(f1[d], c);
    D1 = max(D1, d);
    if (d < L) {
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (vis[v] > vis_ && v != fa) {
                dfs_collect(v, u, d + 1, c);
            }
        }
    }
}
bool check(int M_) {
    M = M_;
    int ok = 0;
    for (int i = 1, u; i <= G && !ok; i ++) {
        vis_ = vis[u = gcs[i]];
        int fu = a[u] >= M;
        for (int j = elast[u]; j && !ok; j = e[j].next) {
            int v = e[j].y;
            if (vis[v] > vis[u]) {
                D1 = 0, dfs_collect(v, u, 1, 0);
                for (int k = D1; k >= 1 && L - k <= D0 && !ok; k --) {
                    ok |= f1[k] + f0[L - k] + fu << 1 > L;
                }
                D0 = max(D0, D1);
                for (int k = 1; k <= D1; k ++) {
                    f0[k] = max(f0[k], f1[k]);
                    f1[k] = 0;
                }
            }
        }
        for (int i = 1; i <= D0; i ++) {
            f0[i] = 0;
        }
        D0 = 0;
    }
    return ok;
}
int main() {
    N = read_int();
    L = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ar[i] = a[i];
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    conq_build(1, N);
    for (int i = 1; i <= N; i ++) {
        vis[i] = vis[i] ? vis[i] : N;
    }
    int l = 1, r = A;
    while (l < r) {
        int mid = l + r + 1 >> 1;
        if (check(ar[mid])) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    printf("%d\n", ar[l]);
    return 0;
}