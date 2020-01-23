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
int son[MAX_N], bro[MAX_N], a[MAX_N];
int dfi[MAX_N][2], dfi_;
i64 s[MAX_N];

void dfs(int u) {
    dfi[u][0] = ++ dfi_;
    for (int v = son[u]; v; v = bro[v]) {
        dfs(v);
    }
    dfi[u][1] = dfi_;
}

//u节点权值+=x
void modify(int u, int x) {
    for (int j = dfi[u][0]; j <= N; j += j & -j) {
        s[j] += x;
    }
}

//查询u子树的权值之和
i64 query(int u) {
    i64 res = 0;
    for (int j = dfi[u][1]; j >= 1; j -= j & -j) {
        res += s[j];
    }
    for (int j = dfi[u][0] - 1; j >= 1; j -= j & -j) {
        res -= s[j];
    }
    return res;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        bro[i] = son[fa];
        son[fa] = i;
    }
    dfs(1);
    for (int i = 1; i <= N; i ++) {
        s[dfi[i][0]] = a[i];
    }
    for (int i = 1; i <= N; i ++) {
        s[i] += s[i - 1];
    }
    for (int i = N; i >= 1; i --) {
        s[i] -= s[i & i - 1];
    }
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
    return 0;
}