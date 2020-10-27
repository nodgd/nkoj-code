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

const int MAX_N = 1000000 + 5;
const int P = 998244353;

int N, K;
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int inv[MAX_N], siz[MAX_N], f[MAX_N][2];
int sn, son[MAX_N], fp[MAX_N];

void dp(int u, int fa) {
    siz[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dp(v, u);
            siz[u] += siz[v];
        }
    }
    sn = 0;
    fp[0] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].y != fa) {
            son[++ sn] = v;
            fp[sn] = 1ll * fp[sn - 1] * f[v][0] % P;
        }
    }
    f[u][0] = (K + siz[u] - 1ll) * inv[siz[u]] % P * fp[sn] % P;
    f[u][1] = (K + N - 1ll) * inv[N] % P * fp[sn] % P;
    int fs = 1;
    for (int i = sn; i >= 1; i --) {
        int v = son[i];
        f[u][1] = (f[u][1] + (K + N - siz[v] - 1ll) * inv[N - siz[v]] % P * f[v][1] % P * fp[i - 1] % P * fs) % P;
        fs = 1ll * fs * f[v][0] % P;
    }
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
    inv[1] = 1;
    for (int i = 2; i <= N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    dp(1, 0);
    printf("%d\n", 1ll * f[1][1] * inv[N] % P);
    return 0;
}