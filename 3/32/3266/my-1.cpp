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

const int MAX_N = 1 << 17 | 5;
const int P = 1000000007;

void fwt(i64 a[], int n, int ty) {
    for (int m = 1; m < n; m <<= 1) {
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                i64 t0 = a[i], t1 = a[i + m];
                a[i] = t0 + t1;
                a[i + m] = t0 - t1;
            }
        }
    }
    for (int i = 0; i < n; i ++) a[i] %= P, a[i] += a[i] < 0 ? P : 0;
    if (ty == -1) {
        i64 x = 1, y = P + 1 >> 1;
        for (int m = 1; m < n; m <<= 1) x = x * y % P;
        for (int i = 0; i < n; i ++) a[i] = a[i] * x % P;
    }
}

int main() {
    static int N, n;
    static i64 a[MAX_N], b[MAX_N];
    N = read_int();
    for (int i = 0; i < N; i ++) a[i] = read_int();
    for (n = 1; n < N; n <<= 1);
    for (int i = 1; i < n; i ++) b[i] = b[i >> 1] + (i & 1);
    fwt(a, n, 1);
    fwt(b, n, 1);
    for (int i = 0; i < n; i ++) a[i] = a[i] * b[i] % P;
    fwt(a, n, -1);
    for (int i = 0; i < N; i ++) printf("%d%c", a[i], i + 1 < N ? ' ' : '\n');
    return 0;
}
