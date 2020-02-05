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

const int MAX_N = 2500 + 5;

int N, D;
int a[MAX_N], f[MAX_N];

int main() {
    N = read_int();
    D = read_int();
    for (int i = 1; i <= N; i ++) {
        char ai = read_char();
        while (ai < 'A') {
            ai = read_char();
        }
        a[i] = a[i - 1] + (ai == 'H' ? 1 : -1);
    }
    for (int i = 1; i <= N; i ++) {
        f[i] = i;
        for (int j = i - 1; j >= 0; j --) {
            int d = abs(a[i] - a[j]);
            if (d == i - j || d <= D) {
                f[i] = min(f[i], f[j] + 1);
            }
        }
    }
    printf("%d\n", f[N]);
    return 0;
}