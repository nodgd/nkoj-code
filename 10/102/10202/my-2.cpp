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

typedef unsigned long long u64;
const int MAX_N = 1000000 + 5;
const int MAX_F = MAX_N / 128 + 5;

int N, n;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int gc, siz[MAX_N], scnt[MAX_N];
u64 f[MAX_F];
long long ans;

void dfs_find_gc(int u, int fa) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_find_gc(v, u);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, N - siz[u]);
    if (ms << 1 <= N) gc = u;
}
void dfs_collect(int u, int fa) {
    siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_collect(v, u);
            siz[u] += siz[v];
        }
    }
    ans += siz[u];
    if (fa == gc) scnt[siz[u]] ++;
}
void dp_update(int k) {
    int k1 = k >> 6, k2 = k & 63;
    if (k2) {
        for (int i = n; i > k1; i --) {
            f[i] |= f[i - k1] << k2;
            f[i] |= f[i - k1 - 1] >> (64 - k2);
        }
        f[k1] |= f[0] << k2;
    } else {
        for (int i = n; i >= k1; i --) {
            f[i] |= f[i - k1];
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = i + 1, y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_find_gc(1, 0);
    dfs_collect(gc, 0);
    n = (N - 1) >> 7;
    f[0] = 1;
    for (int i = 1; i <= N - 1 >> 1; i ++) {
        if (scnt[i] >= 3) {
            int t = scnt[i] - 1 >> 1;
            scnt[i << 1] += t;
            scnt[i] -= t << 1;
        }
        for (int j = 1; j <= scnt[i]; j ++) {
            dp_update(i);
        }
    }
    for (int i = (N - 1) >> 1; i >= 1; i --) {
        if (f[i >> 6] >> (i & 63) & 1) {
            ans += i * (N - 1ll - i);
            break;
        }
    }
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}