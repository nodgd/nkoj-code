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

const int MAX_N = 200000 + 5;
const int MAX_LOG = 20;

int N, LOG;
int depth[MAX_N], dis[MAX_N], f[MAX_N][MAX_LOG];
int Dx, Dy, Dlen;

int get_lca(int u, int v) {
    if (depth[u] < depth[v]) {
        swap(u, v);
    }
    for (int j = LOG; j >= 0; j --) {
        if (depth[f[u][j]] >= depth[v]) {
            u = f[u][j];
        }
    }
    if (u == v) {
        return u;
    }
    for (int j = LOG; j >= 0; j --) {
        if (f[u][j] != f[v][j]) {
            u = f[u][j];
            v = f[v][j];
        }
    }
    return f[u][0];
}

int get_dis(int u, int v) {
    int t = get_lca(u, v);
    return dis[u] + dis[v] - dis[t] * 2;
}

int main() {
    N = read_int();
    depth[1] = 1;
    Dx = 1;
    Dy = 1;
    Dlen = 0;
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        dis[i] = read_int() + dis[fa];
        depth[i] = depth[fa] + 1;
        f[i][0] = fa;
        for (int j = 1; ; j ++) {
            f[i][j] = f[f[i][j - 1]][j - 1];
            if (!f[i][j]) {
                LOG = LOG < j - 1 ? j - 1 : LOG;
                break;
            }
        }
        int tx = get_dis(Dx, i);
        int ty = get_dis(Dy, i);
        if (tx >= ty && tx > Dlen) {
            Dlen = tx;
            Dy = i;
        } else if(ty >= tx && ty > Dlen) {
            Dlen = ty;
            Dx = i;
        }
        printf("%d\n", Dlen);
    }
    return 0;
}