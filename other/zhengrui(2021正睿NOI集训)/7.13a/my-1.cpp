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

int N;
int a[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int f[MAX_N];

void dp(int u, int fa) {
    int t1 = 0, t2 = 0;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dp(v, u);
            if (t1 < f[v]) t2 = t1, t1 = f[v];
            else if (t2 < f[v]) t2 = f[v];
        }
    }
    f[u] = max(t2, a[u]);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        dp(i, 0);
        int ans = a[i];
        for (int j = elast[i]; j; j = enext[j]) {
            ans = max(ans, f[ey[j]]);
        }
        printf("%d%c", ans, i < N ? ' ' : '\n');
    }
    return 0;
}