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
const int MAX_M = 200000 + 5;
const int INF32 = 1000000000;

int N, M, d[MAX_N];
int ey[MAX_M << 1], ez[MAX_M], enext[MAX_M << 1], elast[MAX_N];
int nei[MAX_N];
char color[MAX_N];

void dfs(int u, int fa) {
    color[u] = color[fa] == 'W' ? 'B' : 'W';
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa && ez[j >> 1]) {
            dfs(ey[j], u);
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        d[i] = read_int();
    }
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
        if (nei[x] == 0 || d[y] < d[nei[x]] || d[y] == d[nei[x]] && y < nei[x]) {
            nei[x] = y;
        }
        if (nei[y] == 0 || d[x] < d[nei[y]] || d[x] == d[nei[y]] && x < nei[y]) {
            nei[y] = x;
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (d[i] < d[nei[i]]) {
            printf("-1\n");
            return 0;
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x = ey[i << 1];
        int y = ey[i << 1 | 1];
        if (nei[x] == y) {
            ez[i] = d[x];
        } else if (nei[y] == x) {
            ez[i] = d[y];
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (!color[i]) {
            dfs(i, 0);
        }
    }
    printf("%s\n", color + 1);
    for (int i = 1; i <= M; i ++) {
        printf("%d\n", ez[i] ? ez[i] : INF32);
    }
    return 0;
}