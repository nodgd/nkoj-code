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

const int MAX_N = 1000000 + 5;

int N, ans;
i64 a[MAX_N];

int main() {
    N = read_i64();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_i64();
    }
    for (int l = 1, r = N; l < r; ) {
        if (a[l] == a[r]) {
            l ++, r --;
        } else if (a[l] < a[r]) {
            a[l + 1] += a[l], l ++, ans ++;
        } else {
            a[r - 1] += a[r], r --, ans ++;
        }
    }
    printf("%d\n", ans);
    return 0;
}