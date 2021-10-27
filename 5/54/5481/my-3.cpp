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
const int MAX_N = 1000000 + 5;

int N, f[MAX_N], v[MAX_N];
vector<i64> e[MAX_N], ee;
i64 g[MAX_N][2], ans;

int gf(int u) {
    return u == f[u] ? u : f[u] = gf(f[u]);
}
void dfs(int u, int fa) {
    f[u] = fa;
    for (auto v: e[u]) if (v != fa) dfs(v, u);
}
void dp(int u) {
    g[u][1] = v[u];
    for (auto v: e[u]) if (f[v] == u && !g[v][1]) {
        dp(v);
        g[u][0] += max(g[v][0], g[v][1]);
        g[u][1] += g[v][0];
    }
}

int main() {
    for (int i = N = read_int(); i; i --) f[i] = i;
    for (int i = 1, x; i <= N; i ++) {
        v[i] = read_int(), x = read_int();
        if (gf(i) != gf(x)) {
            e[i].push_back(x);
            e[x].push_back(i);
            f[f[i]] = x;
        } else {
            ee.push_back((i64)i << 32 | x);
        }
    }
    for (i64 z: ee) {
        dfs(z >> 32, 0);
        i64 h[2][4] = {}, i = 0;
        h[0][0] = -1e18;
        for (int x = z; x; x = f[x], i ^= 1) {
            dp(x);
            h[!i][0] = max(h[i][0], h[i][1]) + g[x][0];
            h[!i][1] = h[i][0] + g[x][1];
            h[!i][2] = max(h[i][2], h[i][3]) + g[x][0];
            h[!i][3] = h[i][2] + g[x][1];
        }
        ans += max(max(h[i][0], h[i][1]), h[i][2]);
    }
    printf("%lld\n", ans);
    return 0;
}