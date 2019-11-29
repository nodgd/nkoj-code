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
const int MAX_N = 1000000 + 5;
const int MAX_M = 5000 + 5;
int N, Q, M;
int sa[MAX_N];
int ml[MAX_M], mr[MAX_M], mv[MAX_M];

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        sa[i] = sa[i - 1] + read_int();
    }
    for (int i = 1; i <= Q; i ++) {
        char op = read_char();
        while (op < 'C') {
            op = read_char();
        }
        if (op == 'C') {
            M ++;
            ml[M] = read_int() + 1;
            mr[M] = read_int() + 1;
            mv[M] = read_int();
        } else {
            int ql = read_int() + 1;
            int qr = read_int() + 1;
            i64 res = sa[qr] - sa[ql - 1];
            for (register int j = 1; j <= M; j ++) {
                register int l = max(ml[j], ql);
                register int r = min(mr[j], qr);
                if (l <= r) {
                    res += 1ll * (r - l + 1) * mv[j];
                }
            }
            printf("%lld\n", res);
        }
    }
    return 0;
}