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

int N, cnt[32][2];

int main() {
    N = read_int();
    for (int j = 0; j < 31; j ++) {
        cnt[j][0] = 1;
    }
    for (int i = 1, x = 0; i <= N; i ++) {
        int ai = read_int();
        assert(ai <= 100000);
        x ^= ai;
        for (int j = 0; j < 31; j ++) {
            cnt[j][x >> j & 1] ++;
        }
    }
    long long ans = 0;
    for (int j = 0; j < 31; j ++) {
        ans += 1ll * cnt[j][0] * cnt[j][1] << j;
    }
    printf("%lld\n", ans);
    return 0;
}