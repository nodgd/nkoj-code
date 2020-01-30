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

const int MAX_N = 1000 + 5;
const int MAX_M = 1000000 + 5;

int N, M, scc, pre, ans;
char m[MAX_N][MAX_N];
int s[MAX_N], vis[MAX_N];

void dfs1(int u) {
    vis[u] = -1;
    for (int v = 1; v <= N; v ++) {
        if (!vis[v] && m[u][v]) {
            dfs1(v);
        }
    }
    s[++ pre] = u;
}

void dfs2(int u) {
    vis[u] = scc;
    for (int v = 1; v <= N; v ++) {
        if (m[v][u]) {
            if (vis[v] == -1) {
                dfs2(v);
            } else if (vis[v] != scc) {
                pre = 1;
            }
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            m[i][j] = read_int();
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (!vis[i]) {
            dfs1(i);
        }
    }
    for (int i = N; i >= 1; i --) {
        if (vis[s[i]] == -1) {
            scc ++;
            pre = 0;
            dfs2(s[i]);
            ans += !pre;
        }
    }
    printf("%d\n", ans);
    return 0;
}