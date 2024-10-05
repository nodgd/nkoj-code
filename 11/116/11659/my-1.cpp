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

int T, N, K, ans;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int siz[MAX_N], f[MAX_N];

void dp(int u, int fa) {
    siz[u] = 1;
    int cnt = 0;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dp(v, u);
            siz[u] += siz[v];
            cnt += siz[v] >= K;
        }
    }
    f[u] = -1e9;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            ans = max(ans, f[u] - (siz[v] >= K) + f[v] + (N - siz[u] >= K));
            f[u] = max(f[u], cnt - (siz[v] >= K) + f[v]);
        }
    }
    ans = max(ans, f[u] + (N - siz[u] >= K));
    f[u] = max(f[u], cnt);
}

int main() {
    for (T = read_int(); T --; ) {
        N = read_int(), K = read_int();
        for (int i = 1, j = 2; i < N; i ++) {
            int x = read_int(), y = read_int();
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        ans = 0, dp(1, 0);
        printf("%d\n", ans);
        for (int i = 1; i <= N; i ++) {
            elast[i] = 0;
        }
    }
    return 0;
}