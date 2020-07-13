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

const int MAX_N = 500000 + 5;

int N, K, A, B;
int p[MAX_N], pc[MAX_N], pv[MAX_N];
long long f[MAX_N];

int main() {
    N = read_int();
    K = read_int();
    A = read_int();
    B = read_int();
    for (int i = 1; i <= N; i ++) p[i] = read_int();
    for (int i = 1; i <= N; i ++) pc[p[i] & 0x7fff] ++;
    for (int i = 1; i <= 0x7fff; i ++) pc[i] += pc[i - 1];
    for (int i = N; i >= 1; i --) pv[pc[p[i] & 0x7fff] --] = p[i];
    for (int i = 0; i <= 0x7fff; i ++) pc[i] = 0;
    for (int i = 1; i <= N; i ++) pc[pv[i] >> 15] ++;
    for (int i = 1; i <= 0x7fff; i ++) pc[i] += pc[i - 1];
    for (int i = N; i >= 1; i --) p[pc[pv[i] >> 15] --] = pv[i];
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; p[i] - p[j] > K; j ++);
        f[i] = min(f[i - 1] + A, f[j - 1] + B);
    }
    printf("%lld\n", f[N]);
    return 0;
}