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

int N, B, p, a[MAX_N], c[MAX_N << 1];

int main() {
    N = read_int();
    B = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        p = a[i] == B ? i : p;
    }
    c[N + 0] = 1;
    for (int i = p - 1, x = 0; i >= 1; i --) {
        x += a[i] > B ? 1 : -1;
        c[N + x] ++;
    }
    long long ans = c[N + 0];
    for (int i = p + 1, x = 0; i <= N; i ++) {
        x += a[i] < B ? 1 : -1;
        ans += c[N + x];
    }
    printf("%lld\n", ans);
    return 0;
}