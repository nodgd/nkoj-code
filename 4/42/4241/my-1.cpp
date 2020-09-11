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
const int MAX_M = 7000000 + 5;

int N, M, Q, U, V, T;
int a[MAX_N], b[MAX_M], c[MAX_M];

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    U = read_int();
    V = read_int();
    T = read_int();
    double P = 1.0 * U / V;
    for (int i = 0; i < N; i ++) {
        a[i] = read_int();
    }
    sort(a, a + N, greater<int>());
    int ah = 0, at = N;
    int bh = 0, bt = 0;
    int ch = 0, ct = 0;
    for (int i = 1, it = T; i <= M; i ++) {
        int x = ah != at ? a[ah] : INT_MIN;
        int y = bh != bt ? b[bh] : INT_MIN;
        int z = ch != ct ? c[ch] : INT_MIN;
        int v = x > y ? x > z ? x : z : y > z ? y : z;
        (v == x ? ah : v == y ? bh : ch) ++;
        v += (i - 1) * Q;
        if (i == it) {
            printf("%d ", v);
            it += T;
        }
        int v1 = v * P;
        b[bt ++] = v1 - i * Q;
        c[ct ++] = v - v1 - i * Q;
    }
    printf("\n");
    for (int i = 1, it = T; i <= N + M; i ++) {
        int x = ah != at ? a[ah] : INT_MIN;
        int y = bh != bt ? b[bh] : INT_MIN;
        int z = ch != ct ? c[ch] : INT_MIN;
        int v = x > y ? x > z ? x : z : y > z ? y : z;
        (v == x ? ah : v == y ? bh : ch) ++;
        v += M * Q;
        if (i == it) {
            printf("%d ", v);
            it += T;
        }
    }
    printf("\n");
    return 0;
}