#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int64(i64 x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 1000000 + 5;

int N, M;
int tr_son[MAX_N], tr_bro[MAX_N], a[MAX_N];
int dfi[MAX_N][2], dfi_;
i64 s0[MAX_N], s[MAX_N][2];

void dfs(int u) {
    dfi[u][0] = ++ dfi_;
    s0[dfi_] = s0[dfi_ - 1] + a[u];
    for (int v = tr_son[u]; v; v = tr_bro[v]) {
        dfs(v);
    }
    dfi[u][1] = dfi_;
}

//u子树每个节点权值+=x
void modify(int u, int x) {
    int l = dfi[u][0], r = dfi[u][1];
    i64 xl = 1ll * x * l;
    i64 xr = 1ll * x * (r + 1);
    for (register int j = l; j <= N; j += j & -j) {
        s[j][0] += x;
        s[j][1] += xl;
    }
    for (register int j = r + 1; j <= N; j += j & -j) {
        s[j][0] -= x;
        s[j][1] -= xr;
    }
}

//查询u子树的权值和
i64 query(int u) {
    int l = dfi[u][0], r = dfi[u][1];
    i64 res = 0;
    register i64 res0 = 0, res1 = 0;
    for (register int j = r; j >= 1; j -= j & -j) {
        res0 += s[j][0];
        res1 += s[j][1];
    }
    res += res0 * (r + 1) - res1;
    res0 = res1 = 0;
    for (register int j = l - 1; j >= 1; j -= j & -j) {
        res0 += s[j][0];
        res1 += s[j][1];
    }
    res -= res0 * l - res1;
    res += s0[r] - s0[l];
    return res + a[u];
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        tr_bro[i] = tr_son[fa];
        tr_son[fa] = i;
    }
    dfs(1);
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 1) {
            int u = read_int();
            int x = read_int();
            modify(u, x);
        } else {
            int u = read_int();
            i64 res = query(u);
            write_int64(res);
            write_char('\n');
        }
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}