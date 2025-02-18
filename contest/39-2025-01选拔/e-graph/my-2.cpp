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

const int MAX_N = 500000 + 5;
const int MAX_M = 1000000 + 5;

int N, M;
int E, elast[MAX_N], ey[MAX_M << 1], enext[MAX_M << 1];
int Q, qlast[MAX_N], qv[MAX_M], qnext[MAX_M];
int slast[MAX_N], snext[MAX_N];
int ans[MAX_N], vis[MAX_N], lev[MAX_N];

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        E ++, ey[E] = y, enext[E] = elast[x], elast[x] = E;
        E ++, ey[E] = x, enext[E] = elast[y], elast[y] = E;
    }

    Q ++, qv[Q] = N, qnext[Q] = qlast[0], qlast[0] = Q;
    for (int k = N, l = 0; k; ) {
        for (; l && !qlast[l]; l --);
        int u = qv[qlast[l]], x = 0;
        qlast[l] = qnext[qlast[l]];
        if (vis[u]) continue;
        vis[u] = k; 
        ans[k --] = u;
        for (int j = elast[u], v; j; j = enext[j]) {
            if (!vis[v = ey[j]]) {
                l = max(l, ++ lev[v]);
                Q ++, qv[Q] = v, qnext[Q] = qlast[lev[v]], qlast[lev[v]] = Q;
            } else if (!x || vis[x] > vis[v]) {
                x = v;
            }
        }
        snext[u] = slast[x], slast[x] = u;
    }
    for (int k = N, x, u; k >= 1; k --) {
        if (!slast[x = ans[k]]) continue;
        for (int j = elast[x], v; j; j = enext[j]) {
            if (vis[v = ey[j]] > vis[x]) {
                lev[v] = -x;
            }
        }
        for (int u = slast[x]; u; u = snext[u]) {
            for (int j = elast[u], v; j; j = enext[j]) {
                if (vis[v = ey[j]] > vis[x] && lev[v] != -x) {
                    printf("No\n");
                    fprintf(stderr, "clock=%d\n", clock());
                    return 0;
                }
            }
        }
    }

    printf("Yes\n");
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i], i < N ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}