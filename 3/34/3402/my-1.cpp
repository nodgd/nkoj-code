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

int N, K, ans;
int fath[MAX_N];

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= K; i ++) {
        int m = read_int();
        int x = read_int();
        while (-- m) {
            int y = read_int();
            fath[x] = y;
            x = y;
        }
    }
    int x0 = 1;
    for (; fath[x0] == x0 + 1; x0 ++);
    for (int x = N; x >= x0; x --) {
        if (fath[x]) {
            ans ++;
        }
        fath[x] = 0;
    }
    for (int x = x0; x < N; x ++) {
        if (fath[x] != x + 1) {
            ans ++;
        }
        fath[x] = x + 1;
    }
    printf("%d\n", ans);
    return 0;
}