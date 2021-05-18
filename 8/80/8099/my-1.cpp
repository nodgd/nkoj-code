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

int N, a[MAX_N << 2];
int deg[MAX_N], evis[MAX_N << 1];
int E, ey[MAX_N << 2], enext[MAX_N << 2], elast[MAX_N];
int K, ans[MAX_N << 1];

inline void add_edge(int x, int y) {
    deg[x] ++, deg[y] ++;
    ey[E] = y, enext[E] = elast[x], elast[x] = E ++;
    ey[E] = x, enext[E] = elast[y], elast[y] = E ++;
}
void dfs_euler(int i) {
    for (int j = elast[i]; j; j = enext[j]) {
        if (!evis[j >> 1] && deg[ey[j]]) {
            evis[j >> 1] = 1;
            deg[i] --;
            dfs_euler(ey[j]);
            ans[++ K] = j >> 1;
        }
    }
}
int main() {
    N = read_int();
    for (int i = 1; i <= N << 2; i ++) {
        a[i] = read_int();
    }
    E = 2;
    for (int i = 1; i <= N << 1; i ++) {
        add_edge(a[i], a[N * 4 + 1 - i]);
    }
    for (int i = 1; i <= N; i ++) {
        if (deg[i]) {
            dfs_euler(i);
        }
    }
    for (int i = 1; i <= K; i += 2) {
        printf("%d %d ", ans[i], N * 4 + 1 - ans[i]);
    }
    printf("\n");
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}