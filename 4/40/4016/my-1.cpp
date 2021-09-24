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

const int MAX_N = 2000000 + 5;

int N, M, ans;
int c[MAX_N], s[MAX_N];
int son[MAX_N], bro[MAX_N];
int f[MAX_N], n;

void dfs(int u) {
    for (int v = son[u]; v; v = bro[v]) {
        dfs(v);
    }
    n = 0;
    for (int v = son[u]; v; v = bro[v]) {
        if (c[u] + c[v] <= M) {
            f[++ n] = c[v];
        }
    }
    sort(f + 1, f + 1 + n);
    int &t = c[u];
    for (int i = 1; i <= n && t + f[i] <= M; i ++) {
        ans ++, t += f[i];
    }
}

int main() {
    N = read_int(), M = read_int() - 1;
    for (int i = 1; i <= N; i ++) {
        c[i] = read_int() - 1;
    }
    for (int i = 1; i <= N; i ++) {
        int k = read_int();
        c[i] += k;
        for (; k --; ) {
            int j = read_int() + 1;
            bro[j] = son[i], son[i] = j;
        }
    }
    dfs(1);
    printf("%d\n", ans);
    return 0;
}