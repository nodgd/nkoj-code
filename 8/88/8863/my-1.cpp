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

int N;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int siz[MAX_N], gc, a[MAX_N], bi[MAX_N], bi_, b[MAX_N];
long long ans1, ans2;

void dfs1(int u, int fa) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs1(v, u);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    if (a[u] == u) {
        swap(a[u], a[fa ? fa : ey[elast[u]]]);
        ans1 += 2;
    }
    ms = max(ms, N - siz[u]);
    if (ms << 1 <= N) gc = u;
    ans2 += min(siz[u], N - siz[u]) * 2;
}
int dfs2(int u, int fa) {
    int ms = 0;
    siz[u] = 1, bi[++ bi_] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs2(v, u);
            siz[u] += siz[v];
            ms = max(ms, siz[v]);
        }
    }
    return ms;
}

int main() {
    N = read_int();
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    dfs1(1, 0);
    int s = dfs2(gc, 0);
    for (int i = 1; i <= N; i ++) {
        b[bi[i]] = bi[(i + s - 1) % N + 1];
    }
    printf("%lld %lld\n", ans1, ans2);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", b[i], i < N ? ' ' : '\n');
    }
    return 0;
}