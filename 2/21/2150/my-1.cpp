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

const int MAX_N = 400000 + 5;

int N, h[MAX_N], hl[MAX_N], hr[MAX_N];
int s[MAX_N], top;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        h[i] = read_int();
        for (; top && h[s[top]] >= h[i]; top --) {
            hr[s[top]] = i;
        }
        hl[i] = s[top];
        s[++ top] = i;
    }
    for (; top; top --) {
        hr[s[top]] = N + 1;
    }
    long long ans = 0;
    for (int i = 1; i <= N; i ++) {
        ans = max(ans, h[i] * (hr[i] - hl[i] - 1ll));
    }
    printf("%lld\n", ans);
    return 0;
}