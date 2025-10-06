// 暴暴力：枚举根节点，枚举最值，树形DP
// O(n^3)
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
const int P = 998244353;

int N;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int val[MAX_N], id[MAX_N], rk[MAX_N];
int f[MAX_N];

void dp(int u, int fa, int lim) {
    f[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa && rk[v] <= lim) {
            dp(v, u, lim);
            f[u] = f[u] * (f[v] + 1ll) % P;
        }
    }
}

int main() {
    N = read_int();
    for (int i = 2, j = 2; i <= N; i ++) {
        int x = i, y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        val[i] = read_int(), id[i] = i;
    }
    sort(id + 1, id + 1 + N, [] (int i, int j) {
        return val[i] < val[j] || val[i] == val[j] && i < j;
    });
    for (int i = 1; i <= N; i ++) {
        rk[id[i]] = i;
    }
    
    for (int i = 1; i <= N; i ++) {
        int ans = 0, la = 0;
        for (int k = rk[i]; k <= N; k ++) {
            dp(i, 0, k);
            ans = (ans + 1ll * (f[i] - la + P) * val[id[k]]) % P;
            la = f[i];
        }
        printf("%d\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}