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

int N, M, Q;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int dep[MAX_N];
int lg2[MAX_N << 1], ev[20][MAX_N << 1], E;

void dfs_init(int u, int fa) {
    dep[u] = dep[fa] + 1;
    ev[0][++ E] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
            ev[0][++ E] = u;
        }
    }
}

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    auto dfs = [&] (int u, int fa) {
        dep[u] = dep[fa] + 1;
        ev[0][++ E] = u;
        for (int j = elast[u], v; j; j = enext[j]) {
            if ((v = ey[j]) != fa) {
                this(v, u);
                ev[0][++ E] = u;
            }
        }
    };
    // dfs_init(1, 0);
    for (int i = 2; i <= E; i ++) lg2[i] = lg2[i >> 1] + 1;
    for (int j = 1; j <= lg2[E]; j ++) {

    }





}