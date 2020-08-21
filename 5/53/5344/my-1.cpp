#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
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

const int MAX_N = 200000 + 5;

i64 T, N, P;
pair<i64,i64> a[MAX_N];

int main() {
    T = read_i64();
    while (T --) {
        N = read_i64();
        P = read_i64();
        for (int i = 1; i <= N; i ++) {
            a[i].second = read_i64();
        }
        if (P != 3) {
            for (int i = 1; i <= N; i ++) {
                __int128_t t = a[i].second;
                a[i].first = t * t % P * t % P;
            }
        }
        sort(a + 1, a + 1 + N);
        i64 ans = 0;
        if (P == 3) {
            for (int i = 1, j = 1; i <= N; i ++) {
                for (; a[j].second != a[i].second; j ++);
                if (a[i].second != 0) {
                    ans += i - j;
                }
            }
        } else {
            for (int i = 1, j3 = 1, j1 = 1; i <= N; i ++) {
                for (; a[j3].first != a[i].first; j3 ++);
                for (; a[j1].second != a[i].second; j1 ++);
                if (a[i].second != 0) {
                    ans += j1 - j3;
                }
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}