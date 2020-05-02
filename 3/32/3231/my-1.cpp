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

int N, n[2];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];

void dfs(int u, int fa, int d) {
    n[d] ++;
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa) {
            dfs(ey[j], u, d ^ 1);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs(1, 0, 0);
    long long ans = (n[0] - 1ll) * n[0] + (n[1] - 1ll) * n[1] >> 1;
    printf("%lld\n", ans);
    return 0;
}