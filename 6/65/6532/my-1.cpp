#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int64() {
    i64 x = 0;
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

const int MAX_N = 25 + 5;

i64 f[MAX_N][MAX_N][MAX_N];
i64 sf[MAX_N][MAX_N];

void init() {
    const int n = 25;
    for (int c = 0; c <= n; c ++) {
        auto fc = f[c];
        fc[0][0] = 1;
        sf[c][0] = 1;
        for (int i = 1; i <= n - c; i ++) {
            for (int d = 0; d <= i; d ++) {
                fc[i][d] = fc[i - 1][d - 1] + fc[i - 1][d] * (c + d);
                sf[c][i] += fc[i][d];
            }
        }
    }
}

const char* query(int n, i64 k) {
    static char s[MAX_N];
    k --;
    int c = 0;
    for (int i = 1; i <= n; i ++) {
        for (int si = 1; si <= c + 1; si ++) {
            int cc = c < si ? si : c;
            if (k >= sf[cc][n - i]) {
                k -= sf[cc][n - i];
            } else {
                s[i] = 'A' + si - 1;
                c = cc;
                break;
            }
        }
    }
    s[n + 1] = 0;
    return s + 1;
}

int main() {
    init();
    int T = read_int64();
    while (T --) {
        int n = read_int64();
        i64 k = read_int64();
        puts(query(n, k));
    }
    return 0;
}