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

int N, M, E;
int val[MAX_N];
struct Edit {
    int p, val;
} e[MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        val[i] = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 0) {
            E ++;
            e[E].p = read_int();
            e[E].val = read_int();
        } else {
            int pl = read_int();
            int pr = read_int();
            int x = read_int();
            int td = read_int();
            int res = 0;
            for (int j = pl; j <= pr; j ++) {
                res = max(res, val[j] ^ x);
            }
            for (int j = max(E - td + 1, 1); j <= E; j ++) {
                if (pl <= e[j].p && e[j].p <= pr) {
                    res = max(res, e[j].val ^ x);
                }
            }
            printf("%d\n", res);
        }
    }
    return 0;
}