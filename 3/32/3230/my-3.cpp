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
typedef unsigned long long u64;

int N, Q;
struct Pair {
    int a, b;
    bool operator < (const Pair &t) const {
        return a < t.a;
    }
} s[MAX_N], q[MAX_N];
char ans[MAX_N];


int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        s[i].a = read_int();
        s[i].b = read_int();
        s[i].a = max(s[i].a, s[i].b) - 1;
    }
    sort(s + 1, s + 1 + N);
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        q[i].a = read_int();
        q[i].b = i;
    }
    sort(q + 1, q + 1 + Q);
    u64 F = 0, B = 0;
    for (int i = 1, j = 1, n = 0; i <= N || j <= Q; ) {
        int nr = i <= N && (j > Q || s[i].a <= q[j].a) ? s[i].a : q[j].a;
        int nr8 = (nr - n & ~7) + n;
        for (; n < nr8; n += 8) {
            F = F << 1 | (bool) (~F & B);
            F = F << 1 | (bool) (~F & B);
            F = F << 1 | (bool) (~F & B);
            F = F << 1 | (bool) (~F & B);
            F = F << 1 | (bool) (~F & B);
            F = F << 1 | (bool) (~F & B);
            F = F << 1 | (bool) (~F & B);
            F = F << 1 | (bool) (~F & B);
        }
        for (; n < nr; n ++) {
            F = F << 1 | (bool) (~F & B);
        }
        if (i <= N && n == s[i].a) B |= 1ull << s[i ++].b - 1;
        else ans[q[j ++].b] = (F & 1) + '0';
    }
    printf("%s\n", ans + 1);
    return 0;
}