#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline u64 read_int() {
    u64 x = 0;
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

int N, K, Ty;
u64 ans;
bitset<101> e[MAX_N];
int dfn[MAX_N], low[MAX_N], dfn_;
int s_top, s[MAX_N], ins[MAX_N];
int f[MAX_N];

void dfs_tarjan(int u) {
    dfn[u] = low[u] = ++ dfn_;
    s[++ s_top] = u, ins[u] = 1;
    for (int i = e[u]._Find_first(); i < e[u].size(); i = e[u]._Find_next(i)) {
        int v = u + i - K;
        if (!dfn[v]) {
            dfs_tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (ins[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] != low[u]) return;
    for (int v = 0; v != u; ) {
        v = s[s_top --];
        ins[v] = 0;
        f[v] = u;
    }
}

int main() {
    N = read_int(), K = read_int(), Ty = read_int();
    for (int x = 1; x <= N; x ++) {
        u64 e1 = read_int(), e2 = read_int();
        e1 = (e1 ^ ans * Ty) << 1;
        e2 = (e2 ^ ans & Ty) << 1;
        int k = min(K, x - 1);
        for (int i = 1; i <= k; i ++) {
            if (e1 >> i & 1) e[x - i].set(K + i);
            if (e2 >> i & 1) e[x].set(K - i);
        }
        s_top = dfn_ = 0;
        dfs_tarjan(x);
        ans = 0;
        for (int i = 1; i <= k; i ++) {
            if (f[x - i] == x) ans |= 1ull << i;
        }
        printf("%llu\n", ans >> 1);
        fflush(stdout);
        for (int i = 1; i <= x; i ++) dfn[i] = 0;
    }
    return 0;
}