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

const int MAX_N = 1000 + 5;

int N, M, R, C, ans;
int a[MAX_N][MAX_N];

int main() {
    N = read_int();
    M = read_int();
    R = read_int();
    C = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = a[i][j - 1] + a[i - 1][j] - a[i - 1][j - 1] + read_int();
        }
    }
    for (int i = R; i <= N; i ++) {
        for (int j = C; j <= M; j ++) {
            ans = max(ans, a[i][j] + a[i - R][j - C] - a[i - R][j] - a[i][j - C]);
        }
    }
    printf("%d\n", ans);
    return 0;
}