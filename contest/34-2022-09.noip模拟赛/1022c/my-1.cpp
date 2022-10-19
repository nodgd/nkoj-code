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

const int MAX_N = 500000 + 5;

int N, K;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int col[MAX_N], vis[MAX_N];
int fath[MAX_N], dep[MAX_N], anc[MAX_N], top[MAX_N];

int get_fath(int x, int f[]) {
    return x == f[x] ? x : f[x] = get_fath(f[x], f);
}
void cover(int x, int d) {
    for (; dep[x = get_fath(x, top)] >= d; top[x] = fath[x]);
}
void dfs(int u, int fa) {
    fath[u] = fa, dep[u] = dep[fa] + 1, anc[u] = top[u] = u;
    if (vis[col[u]]) {
        int v = vis[col[u]], d = dep[get_fath(v, anc)];
        dep[v] > d ? cover(fath[v], d), cover(fath[u], d) : cover(fath[u], d + 1);
    }
    vis[col[u]] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs(v, u), anc[v] = u;
        }
    }
}

int main() {
    N = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        col[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs(1, 0);
    int cnt = 0;
    for (int i = 1; i <= N; i ++) {
        if (top[i] == i && ~vis[col[i]]) {
            cnt ++, vis[col[i]] = -1;
        }
    }
    printf("%d\n", cnt);
    for (int i = 1, j = 1; i <= K; i ++) {
        if (vis[i] == -1) {
            printf("%d%c", i, j ++ < cnt ? ' ' : '\n');
        }
    }
    return 0;
}