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

const int MAX_N = 20 + 5;

int N, T, M;
int a[MAX_N], aa[MAX_N], b[MAX_N][MAX_N], f[MAX_N][MAX_N];

int main() {
    N = read_int();
    T = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int l = 1; l <= N; l ++) {
        for (int r = l; r <= N; r ++) {
            int n = r - l + 1;
            for (int i = l; i <= r; i ++) {
                aa[i - l + 1] = a[i];
            }
            sort(aa + 1, aa + 1 + n);
            for (int i = 1, s = 0; i <= n; i ++) {
                if ((s += aa[i]) <= T) {
                    b[l][r] ++;
                } else {
                    break;
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            f[i][j] = max(f[i - 1][j], f[i][j - 1]);
            for (int ii = i - 1; ii >= 0; ii --) {
                f[i][j] = max(f[i][j], f[ii][j - 1] + b[ii + 1][i]);
            }
        }
    }
    printf("%d\n", f[N][M]);
    return 0;
}