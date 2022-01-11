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

int N;
int a[MAX_N];
int K, f[MAX_N], g[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    g[K = 0] = -1e9;
    for (int i = N; i >= 1; i --) {
        int j = lower_bound(g, g + K + 1, -a[i]) - g;
        K = max(K, f[i] = j);
        g[j] = -a[i];
    }
    printf("%d\n", K);
    for (int i = 1; i <= N; i ++) {
        if (f[i] == K) {
            printf("%d%c", a[i], -- K ? ' ' : '\n');
        }
    }
    return 0;
}