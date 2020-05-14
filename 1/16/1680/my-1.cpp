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

const int MAX_N = 1000000 + 5;

int n, a[MAX_N], b[MAX_N], c[MAX_N], p[MAX_N], s[MAX_N];
long long ans;

int main() {
    n = read_int();
    for (int i = 1; i <= n; a[i ++] = read_int());
    for (int i = 1; i <= n; b[i ++] = read_int());
    for (int i = 1; i <= n; c[i ++] = read_int());
    for (int i = 1; i <= n; i ++) p[a[i]] = i;
    for (int i = 1; i <= n; i ++) {
        for (int j = b[p[i]]; j >= 1; j -= j & -j) ans += s[j];
        for (int j = b[p[i]]; j <= n; j += j & -j) s[j] ++;
    }
    for (int i = n; i >= 1; i --) {
        for (int j = c[p[i]]; j <= n; j += j & -j) s[j] --;
        for (int j = c[p[i]]; j >= 1; j -= j & -j) ans += s[j];
    }
    for (int i = 1; i <= n; i ++) p[b[i]] = i;
    for (int i = 1; i <= n; i ++) {
        for (int j = c[p[i]]; j >= 1; j -= j & -j) ans += s[j];
        for (int j = c[p[i]]; j <= n; j += j & -j) s[j] ++;
    }
    ans = ans - 1ll * n * (n - 1) / 2 >> 1;
    printf("%lld\n", ans);
    return 0;
}