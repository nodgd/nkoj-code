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

const int MAX_N = 100000 + 5;
int N, Q;
char c[MAX_N];

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        if (op == 1) {
            int l = read_int();
            int r = read_int();
            for (register int j = l; j <= N; j += j & -j) {
                c[j] ^= 1;
            }
            for (register int j = r + 1; j <= N; j += j & -j) {
                c[j] ^= 1;
            }
        } else {
            int k = read_int();
            register char res = 0;
            for (register int j = k; j >= 1; j -= j & -j) {
                res ^= c[j];
            }
            printf("%d\n", (int) res);
        }
    }
}