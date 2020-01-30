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

const int MAX_N = 300 + 5;
const int INF32 = 999999999;

int N, M;
int a[MAX_N][MAX_N][MAX_N];
int f[MAX_N][MAX_N];

inline int max(int a, int b, int c = -INF32) {
    a = a < b ? b : a;
    a = a < c ? c : a;
    return a;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int w = read_int();
        int l = read_int();
        int r = read_int();
        for (int k = l; k <= r; k ++) {
            a[k][l][r] = w;
        }
    }
    for (int k = 1; k <= N; k ++) {
        for (int l = k; l >= 1; l --) {
            for (int r = k; r <= N; r ++) {
                a[k][l][r] = max(a[k][l][r], a[k][l + 1][r], a[k][l][r - 1]);
            }
        }
    }
    for (int l = N; l >= 1; l --) {
        for (int r = l; r <= N; r ++) {
            f[l][r] = max(f[l + 1][r], f[l][r - 1]);
            for (int k = l; k <= r; k ++) {
                f[l][r] = max(f[l][r], a[k][l][r] + f[l][k - 1] + f[k + 1][r]);
            }
        }
    }
    printf("%d\n", f[1][N]);
    return 0;
}