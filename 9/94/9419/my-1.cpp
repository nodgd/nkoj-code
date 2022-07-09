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

typedef long long i64;
const int MAX_N = 20 + 1;
const int MAX_2N = 1 << 20 | 5;

int N, M;
int a[MAX_N][MAX_2N];
int b[MAX_2N];
i64 f[MAX_2N], ans;

int main() {
    N = read_int(), M = read_int();
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            int t = read_int();
            a[i][j] = t;
            if (t >= 0) b[j] |= 1 << i;
        }
    }
    for (int j = 0; j < M ; j ++) {
        for (int i = 0; i < N; i ++) {
            if (b[j] & 1 << i) {
                f[b[j]] += a[i][j];
                f[b[j] ^ 1 << i] -= a[i][j];
            }
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < 1 << N; j ++) {
            if (j & 1 << i) {
                f[j ^ 1 << i] += f[j];
            }
        }
    }
    for (int j = 0; j < 1 << N; j ++) {
        ans = ans < f[j] ? f[j] : ans;
    }
    printf("%lld\n", ans);
    return 0;
}