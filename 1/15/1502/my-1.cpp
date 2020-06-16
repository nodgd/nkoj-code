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

const int MAX_N = 1 << 20 | 5;
const int P = 1000000007;

int N, M, n, f[MAX_N], p[MAX_N];

int main() {
    N = read_int();
    for (int i = p[0] = 1; i <= N; i ++) {
        p[i] = p[i - 1] << 1;
        p[i] -= p[i] >= P ? P : 0;
    }
    M = read_int();
    n = 1 << M;
    while (N --) {
        int k = read_int(), s = 0;
        while (k --) {
            s |= 1 << read_int() - 1;
        }
        f[s] ++;
    }
    for (int m = 1; m < n; m <<= 1) {
        for (register int k = m << 1; k <= n; k += m << 1) {
            for (register int i = k - m; i < k; i ++) {
                f[i] += f[i - m];
                f[i] -= f[i] >= P ? P : 0;
            }
        }
    }
    for (register int i = 0; i < n; i ++) {
        f[i] = p[f[i]];
    }
    p[0] = M & 1 ? -1 : 1;
    for (register int i = 1; i < n; i ++) {
        p[i] = -p[i & i - 1];
    }
    register long long ans = 0;
    for (register int i = 0; i < n; i ++) {
        ans += f[i] * p[i];
    }
    ans = (ans % P + P) % P;
    printf("%lld\n", ans);
    return 0;
}