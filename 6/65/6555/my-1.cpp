#include <stdio.h>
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

int N, Q;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int dfi[MAX_N][2], dfi_, old_id[MAX_N];
set<int> cr[MAX_N];
i64 s[MAX_N][2];

void dfs(int u, int fa) {
    dfi[u][0] = ++ dfi_;
    old_id[dfi_] = u;
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa) {
            dfs(ey[j], u);
        }
    }
    dfi[u][1] = dfi_;
}

void bit_modify(int l, int r, int v) {
    int vv = l * v;
    for (register int j = l; j <= N; j += j & -j) {
        s[j][0] += v;
        s[j][1] += vv;
    }
    vv = (r + 1) * v;
    for (register int j = r + 1; j <= N; j += j & -j) {
        s[j][0] -= v;
        s[j][1] -= vv;
    }
}

i64 bit_query(int l, int r) {
    i64 res = 0, res0 = 0, res1 = 0;
    for (register int j = r; j >= 1; j -= j & -j) {
        res0 += s[j][0];
        res1 += s[j][1];
    }
    res = res0 * (r + 1) - res1;
    res0 = res1 = 0;
    for (register int j = l - 1; j >= 1; j -= j & -j) {
        res0 += s[j][0];
        res1 += s[j][1];
    }
    res -= res0 * l - res1;
    return res;
}

void paint(int u, int c) {
    int l = dfi[u][0], r = dfi[u][1];
    auto it = cr[c].upper_bound(l);
    if (it != cr[c].begin()) {
        it --;
        if (dfi[old_id[*it]][1] >= r) {
            return;
        }
    }
    while (true) {
        auto it = cr[c].lower_bound(l);
        if (it == cr[c].end() || *it > r) {
            break;
        }
        int v = old_id[*it];
        bit_modify(dfi[v][0], dfi[v][1], -1);
        cr[c].erase(it);
    }
    bit_modify(l, r, 1);
    cr[c].insert(l);
}

i64 query(int u) {
    return bit_query(dfi[u][0], dfi[u][1]);
}

int main() {
    N = read_int();
    Q = read_int();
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
    dfs(1, 0);
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        int x = read_int();
        if (op == 1) {
            int c = read_int();
            paint(x, c);
        } else {
            i64 res = query(x);
            printf("%lld\n", res);
        }
    }
    return 0;
}