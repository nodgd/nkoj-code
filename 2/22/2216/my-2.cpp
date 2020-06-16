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
int elast[MAX_N], f[MAX_N], fv[MAX_N], ans, ansv[2];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];

inline void umax(int &x, int y) {
    x = x < y ? y : x;
}
void dp(int u, int fa) {
    f[u] = 0;
    fv[u] = u;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dp(v, u);
            if (ans < f[u] + f[v] + e[j].z) {
                ans = f[u] + f[v] + e[j].z;
                ansv[0] = fv[u];
                ansv[1] = fv[v];
            }
            if (f[u] < f[v] + e[j].z) {
                f[u] = f[v] + e[j].z;
                fv[u] = fv[v];
            }
        }
    }
}
int dfs(int u, int fa, int tar) {
    int res = u == tar;
    for (int j = elast[u]; j && !res; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            res = dfs(v, u, tar);
            if (res) {
                e[j].z = - e[j].z;
                e[j ^ 1].z = - e[j ^ 1].z;
            }
        }
    }
    return res;
}

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].z = 1;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].z = 1;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    int Ans = N - 1 << 1;
    dp(1, 0);
    Ans = Ans - ans + 1;
    if (K == 2) {
        dfs(ansv[0], 0, ansv[1]);
        ans = 0;
        dp(1, 0);
        Ans = Ans - ans + 1;
    }
    printf("%d\n", Ans);
    return 0;
}