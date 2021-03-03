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
const int MAX_K = 10 + 2;
const int P = 998244353;

int N, K;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int C[MAX_K][MAX_K];
int f[MAX_N][2][MAX_K], ones[MAX_K], t0[MAX_K], t1[MAX_K];

void poly_copy(int a[MAX_K], const int b[MAX_K]) {
    for (int i = 0; i <= K; i ++) {
        a[i] = b[i];
    }
}
void poly_add(int c[MAX_K], const int a[MAX_K], const int b[MAX_K]) {
    for (int i = 0; i <= K; i ++) {
        c[i] = a[i] + b[i];
        c[i] -= c[i] >= P ? P : 0;
    }
}
void poly_mul(int c[MAX_K], const int a[MAX_K], const int b[MAX_K]) {
    for (int i = 0; i <= K; i ++) {
        for (int j = c[i] = 0; j <= i; j ++) {
            c[i] = (c[i] + 1ll * a[j] * b[i - j] % P * C[i][j]) % P;
        }
    }
}

void dfs(int u, int fa) {
    f[u][0][0] = f[u][1][0] = 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs(v, u);
            poly_add(t0, f[v][0], f[v][1]);
            poly_mul(t1, f[u][0], t0);
            poly_copy(f[u][0], t1);
            poly_mul(t0, ones, f[v][1]);
            poly_add(t1, t0, f[v][0]);
            poly_mul(t0, t1, f[u][1]);
            poly_copy(f[u][1], t0);
        }
    }
}

int main() {
    N = read_int();
    read_int();
    K = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    for (int i = 0; i <= K; i ++) {
        C[i][0] = C[i][i] = ones[i] = 1;
        for (int j = 1;j < i; j ++) {
            C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
            C[i][j] -= C[i][j] >= P ? P : 0;
        }
    }
    dfs(1, 0);
    int ans = f[1][0][K] + f[1][1][K];
    ans -= ans >= P ? P : 0;
    printf("%d\n", ans);
    return 0;
}