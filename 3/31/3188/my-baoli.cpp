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

const int MAX_N = 100000 + 5;

int N, M;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N], ez[MAX_N];
int fath[MAX_N], depth[MAX_N], vis[MAX_N], vis_time;

void dfs(int u, int fa) {
    fath[u] = fa;
    depth[u] = depth[fa] + 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs(v, u);
        }
    }
}

void visit_path(int u, int v) {
    ++ vis_time;
    if (depth[u] < depth[v]) {
        swap(u, v);
    }
    while (depth[u] > depth[v]) {
        vis[u] = vis_time;
        u = fath[u];
    }
    while (u != v) {
        vis[u] = vis_time;
        vis[v] = vis_time;
        u = fath[u];
        v = fath[v];
    }
    vis[u] = vis_time;
}

void modify_path(int u, int v) {
    visit_path(u, v);
    for (int i = 1; i < N; i ++) {
        int x = ey[i << 1];
        int y = ey[i << 1 | 1];
        if (vis[x] == vis_time && vis[y] == vis_time) {
            ez[i] ^= 1;
        }
    }
}

void modify_neigh(int u, int v) {
    visit_path(u, v);
    for (int i = 1; i < N; i ++) {
        int x = ey[i << 1];
        int y = ey[i << 1 | 1];
        if ((vis[x] == vis_time) ^ (vis[y] == vis_time)) {
            ez[i] ^= 1;
        }
    }
}

int query_path(int u, int v) {
    visit_path(u, v);
    int res = 0;
    for (int i = 1; i < N; i ++) {
        int x = ey[i << 1];
        int y = ey[i << 1 | 1];
        if (vis[x] == vis_time && vis[y] == vis_time) {
            res +=ez[i];
        }
    }
    return res;
}

int main() {
    N = read_int();
    for (int i = 1, j = 2; i < N; i ++) {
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
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int a = read_int();
        int b = read_int();
        if (op == 1) {
            modify_path(a, b);
        } else if (op == 2) {
            modify_neigh(a, b);
        } else {
            int res = query_path(a, b);
            printf("%d\n", res);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}