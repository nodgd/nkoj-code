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

const int MAX_N = 5000 + 5;
const int P = 1000000007;

int N, M;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int sf[MAX_N], f[MAX_N][MAX_N];

void dp(int u, int fa) {
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dp(v, u);
            register int *fu = f[u], *fv = f[v];
            for (register int i = 1; i <= M; i ++) {
                fu[i] = 1ll * fu[i] * (sf[v] - fv[i] + P) % P;
            }
        }
    }
    register int *fu = f[u];
    for (int i = 1; i <= M; i ++) {
        sf[u] += fu[i], sf[u] -= sf[u] >= P ? P : 0;
    }
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int k = read_int(); k --; f[i][read_int()] = 1);
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dp(1, 0);
    printf("%d\n", sf[1]);
    return 0;
}