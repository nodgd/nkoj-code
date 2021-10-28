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

typedef long long i64;
const int MAX_N = 100000 + 5;

int N;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int dfn[MAX_N], id[MAX_N], dfn_;
int a[MAX_N], b[MAX_N];
i64 f[MAX_N];

bool cmp_pos(int i, int j) {
    if (b[i] != b[j]) return b[i] < b[j];
    if (f[i] != f[j]) return f[i] < f[j];
    return i < j;
}
i64 cross(int i, int j, int k) {
    return (b[j] - b[i]) * (f[k] - f[i]) - (b[k] - b[i]) * (f[j] - f[i]);
}

void dp(int u, int fa) {
    id[dfn[u] = ++ dfn_] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dp(v, u);
        }
    }
    if (dfn[u] != dfn_) {
        f[u] = 1e18;
        for (int i = dfn[u] + 1; i <= dfn_; i ++) {
            int v = id[i];
            f[u] = min(f[u], f[v] + 1ll * a[u] * b[v]);
        }
    }
}

int main() {
    srand(12345);
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dp(1, 0);
    for (int i = 1; i <= N; i ++) {
        printf("%lld\n", f[i]);
    }
    return 0;
}