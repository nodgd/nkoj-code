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

const int MAX_N = 12 + 5;
const int MAX_M = 132 + 5;
const int INF32 = 999999999;

int N, M, T, V;
struct Edge {
    int y, t, z, next, f;
};
Edge e[MAX_M];
int elast[MAX_N];
int ans_t, ans_z;

void add_path(int x, int y, int t, int z, int &j) {
    e[j].y = y;
    e[j].t = t;
    e[j].z = z;
    e[j].next = elast[x];
    elast[x] = j ++;
}

void dfs(int u, int now_t, int now_z) {
    if (u == N) {
        if (ans_z > now_z || ans_z == now_z && ans_t > now_t) {
            ans_z = now_z;
            ans_t = now_t;
        }
        return;
    }
    for (int j = elast[u]; j; j = e[j].next) {
        if (!e[j].f && now_t + e[j].t <= T && now_z >= e[j].z) {
            e[j].f = 1;
            e[j ^ 1].f = 1;
            dfs(e[j].y, now_t + e[j].t, now_z - e[j].z);
            e[j].f = 0;
            e[j ^ 1].f = 0;
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
    T = read_int();
    V = read_int();
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int t = read_int();
        int z = read_int();
        add_path(x, y, t, z, j);
        add_path(y, x, t, z, j);
    }
    ans_z = V;
    ans_t = T;
    dfs(1, 0, V);
    printf("%d %d\n", ans_t, ans_z);
    return 0;
}