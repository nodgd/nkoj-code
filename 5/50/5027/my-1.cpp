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

const int MAX_N = 10000 + 5;

int N, x[MAX_N];

int gcd(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    int T = read_int();
    while (T --) {
        N = read_int();
        for (int i = 1; i <= N; i ++) {
            x[i] = read_int();
        }
        for (int i = 1; i <= N; i ++) {
            if (i != 2) {
                int d = gcd(x[i], x[2]);
                x[i] /= d;
                x[2] /= d;
            }
        }
        printf(x[2] == 1 ? "YES\n" : "NO\n");
    }
    return 0;
}