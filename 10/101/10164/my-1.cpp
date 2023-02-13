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

const int MAX_N = 500000 + 5;

int N, M;
int a[MAX_N], sa[MAX_N], b[MAX_N];

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int(), sa[i] = sa[i - 1] + a[i];
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int(), l = read_int(), r = read_int(), x = op < 3 ? read_int() : 0;
        if (op == 1) {
            int len = r - l + 1 & ~7;
            int *p = 
            for (int i = l; i <= r; i ++) {
                a[i] = x;
            }
            for (int i = l; i <= N; i ++) {
                sa[i] = sa[i - 1] + a[i];
            }
        } else if (op == 2) {
            for (int i = l; i <= r; i ++) {
                b[i] = x;
            }
        } else {
            for (int i = l; i <= r; i ++) {
                x += sa[b[i]];
            }
            printf("%u\n", x);            
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}