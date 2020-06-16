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

int N, K;
int elast[MAX_N], f[MAX_N][4];
struct Edge {
    int y, next;
} e[MAX_N << 1];

inline void umax(int &x, int y) {
    x = x < y ? y : x;
}

void dp(int u, int fa) {
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dp(v, u);
            umax(f[u][3], f[v][3]);
            umax(f[u][3], f[u][2] + f[v][0] + 1);
            umax(f[u][3], f[u][0] + f[v][2] + 1);
            umax(f[u][3], f[u][1] + f[v][1]);
            umax(f[u][2], f[u][0] + f[v][1]);
            umax(f[u][2], f[u][1] + f[v][0] + 1);
            umax(f[u][2], f[v][2] + 1);
            umax(f[u][1], f[v][1]);
            umax(f[u][1], f[u][0] + f[v][0] + 1);
            umax(f[u][0], f[v][0] + 1);
        }
    }
    umax(f[u][1], f[u][0]);
    umax(f[u][2], f[u][1]);
    umax(f[u][3], f[u][2]);
}

int main() {
    N = read_int();
    K = read_int();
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
    dp(1, 0);
    int ans = f[1][K * 2 - 1];
    ans = (N - 1 << 1) - ans + K;
    printf("%d\n", ans);
    return 0;
}