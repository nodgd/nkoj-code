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

int N, M;
int a[MAX_N], l[MAX_N], r[MAX_N], u[MAX_N], flu[MAX_N], fru[MAX_N], ans;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[j] = read_char();
            while (a[j] < '0') {
                a[j] = read_char();
            }
            a[j] -= '0';
            l[j] = a[j] ? 0 : l[j - 1] + 1;
        }
        for (int j = M; j >= 1; j --) {
            r[j] = a[j] ? 0 : r[j + 1] + 1;
            flu[j] = a[j] ? min(min(u[j], l[j - 1]), flu[j - 1]) + 1: 0;
            ans = max(ans, flu[j]);
        }
        for (int j = 1; j <= M; j ++) {
            fru[j] = a[j] ? min(min(u[j], r[j + 1]), fru[j + 1]) + 1 : 0;
            ans = max(ans, fru[j]);
            u[j] = a[j] ? 0 : u[j] + 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}