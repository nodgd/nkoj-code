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

const int MAX_N = 50000 + 5;

int N, Q;
int lg2[MAX_N], f[20][MAX_N], g[20][MAX_N];

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        g[0][i] = f[0][i] = read_int();
    }
    for (int i = 2; i <= N; i ++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    for (int j = 1; 1 << j <= N; j ++) {
        int *f0 = f[j] + (N - (1 << j) + 1);
        int *f1 = f[j - 1] + (N - (1 << j) + 1);
        int *f2 = f1 + (1 << j - 1);
        for (; f0 > f[j]; f0 --, f1 --, f2 --) {
            *f0 = *f1 < *f2 ? *f2 : *f1;
        }
        int *g0 = g[j] + (N - (1 << j) + 1);
        int *g1 = g[j - 1] + (N - (1 << j) + 1);
        int *g2 = g1 + (1 << j - 1);
        for (; g0 > g[j]; g0 --, g1 --, g2 --) {
            *g0 = *g1 > *g2 ? *g2 : *g1;
        }
    }
    for (; Q --; ) {
        int l = read_int(), r = read_int();
        int j = lg2[r - l + 1];
        int x = max(f[j][l], f[j][r - (1 << j) + 1]);
        int y = min(g[j][l], g[j][r - (1 << j) + 1]);
        printf("%d\n", x - y);
    }
    return 0;
}