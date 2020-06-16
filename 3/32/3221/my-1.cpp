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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

typedef unsigned long long u64;

const int MAX_N = 100000 + 5;

int A, B, Q;
u64 a[MAX_N / 64 + 5], b[MAX_N / 64 + 5];
int ans0[MAX_N], ans1[MAX_N];
char buf[MAX_N];

int main() {
    A = read_int();
    B = read_int();
    read_string(buf);
    for (int i = A - 1; i >= 0; i --) {
        a[i >> 6] = a[i >> 6] << 1 | buf[i] - '0';
    }
    read_string(buf);
    for (int j = B - 1; j >= 0; j --) {
        b[j >> 6] = b[j >> 6] << 1 | buf[j] - '0';
    }
    for (int i = 0; i < A; i ++) {
        register int res = 0, i0 = i & 63, i1 = 64 - i0;
        register u64 *aij = a + (i >> 6), *bj = b, *bn = b + (B + 63) / 64;
        while (bj != bn) {
            res += __builtin_popcount(*aij >> i0 & *bj);
            aij ++;
            res += __builtin_popcount(*(aij + 1) & *bj >> i1);
            bj ++;
        }
        ans0[i] = res;
    }
    for (int i = 0; i < B; i ++) {
        register int res = 0, i0 = i & 63, i1 = 64 - i0;
        register u64 *bij = b + (i >> 6), *aj = a, *an = a + (A + 63) / 64;
        while (aj != an) {
            res += __builtin_popcount(*bij >> i0 & *aj);
            bij ++;
            res += __builtin_popcount(*(bij + 1) & *aj >> i1);
            aj ++;
        }
        ans1[i] = res;
    }
    Q = read_int();
    while (Q --) {
        int i = read_int();
        int j = read_int();
        int res = i >= j ? ans0[i - j] : ans1[j - i];
        printf("%d\n", res);
    }
    return 0;
}