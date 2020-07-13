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

const int MAX_N = 300000 + 5;

int N, K, M;
int a[MAX_N], g[MAX_N];

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    g[M = 0] = -1;
    for (int i = 1; i < K; i ++) {
        int j = lower_bound(g, g + M + 1, a[i]) - g;
        g[j] = a[i];
        M = max(M, j);
    }
    int ans_l = lower_bound(g, g + M + 1, a[K]) - g;
    g[M = 0] = 1 << 31;
    for (int i = N; i > K; i --) {
        int j = lower_bound(g, g + M + 1, -a[i]) - g;
        g[j] = -a[i];
        M = max(M, j);
    }
    int ans_r = lower_bound(g, g + M + 1, -a[K]) - g;
    printf("%d\n", ans_l + ans_r - 1);
    return 0;
}