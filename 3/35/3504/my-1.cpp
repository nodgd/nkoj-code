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

const int MAX_N = 50000 + 5;
const int INF32 = 999999999;

int N, C;
int a[MAX_N], b[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int f[MAX_N][4], g[MAX_N][4], ans;

inline void umax(int &a, int b) {
    a = a < b ? b : a;
}

void dp(int u, int fa) {
    f[u][b[u] ^ 1] = 0;
    for (int i = b[u]; i <= C; i ++) {
        f[u][i] = a[u];
    }
    g[u][0] = 0;
    for (int i = 1; i <= C; i ++) {
        g[u][i] = a[u];
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dp(v, u);
            for (int i = 0; i < C; i ++) {
                umax(ans, f[u][i] + g[v][C - i]);
                umax(ans, f[v][i] + g[u][C - i]);
            }
            for (int i = b[u]; i <= C; i ++) {
                umax(f[u][i], f[v][i - b[u]] + a[u]);
            }
            for (int i = 1; i <= C; i ++) {
                umax(g[u][i], g[v][i - b[u]] + a[u]);
            }
        }
    }
}

int main() {
    N = read_int(); 
    C = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        b[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int() + 1;
        int y = read_int() + 1;
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dp(1, 0);
    printf("%d\n", ans);
    return 0;
}