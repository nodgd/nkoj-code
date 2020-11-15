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

int N, M;
i64 s[MAX_N];

inline i64 sub(i64 c, i64 a) {
    i64 ia = 0, b = 0;
    for (register int i = 0; i < 10; i ++) {
        ia |= (i64) i << ((a >> (i << 2) & 15) << 2);
    }
    for (register int i = 0; i < 10; i ++) {
        b |= (ia >> ((c >> (i << 2) & 15) << 2) & 15) << (i << 2);
    }
    return b;
}
inline void print(i64 a) {
    static char buf[32] = "0 1 2 3 4 5 6 7 8 9\n";
    for (register int i = 0; i < 10; i ++) {
        buf[i << 1] = '0' + (a >> (i << 2) & 15);
    }
    printf("%s", buf);
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 0; i < 10; i ++) {
        s[0] |= (i64) i << (i << 2);
    }
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        int y = read_int();
        i64 d = (s[i - 1] >> (x << 2) & 15) ^ (s[i - 1] >> (y << 2) & 15);
        s[i] = s[i - 1] ^ (d << (x << 2)) ^ (d << (y << 2));
    }
    for (int i = 1; i <= M; i ++) {
        int l = read_int();
        int r = read_int();
        print(sub(s[r], s[l - 1]));
    }
    return 0;
}