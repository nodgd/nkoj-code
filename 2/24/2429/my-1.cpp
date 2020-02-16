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

typedef long long i64;

const int MAX_N = 100000 + 5;

int N, a[MAX_N];
i64 fl[MAX_N], fr[MAX_N], ans;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 2; i <= N; i ++) {
        fl[i] = fl[i - 1] + max(0, a[i - 1] - a[i] + 1);
    }
    for (int i = N - 1; i >= 1; i --) {
        fr[i] = fr[i + 1] + max(0, a[i + 1] - a[i] + 1);
    }
    ans = ~0ull >> 1;
    for (int i = 1; i < N; i ++) {
        ans = min(ans, max(fl[i], fr[i + 1]));
    }
    printf("%lld\n", ans);
    return 0;
}