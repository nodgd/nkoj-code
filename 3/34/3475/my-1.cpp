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

const int MAX_N = 1000 + 5;
const int MAX_M = 1000000 + 5;

int N, M, m;
int a[MAX_N], b[MAX_M], c[MAX_M];

void erase(int x, int xt) {
    int l = 1, r = m;
    while (l < r) {
        int mid = l + r >> 1;
        if (b[mid] < x) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    c[l] -= xt;
}

inline int gcd(int x, int y) {
    while (y) {
        int t = x % y;
        x = y;
        y = t;
    }
    return x;
}

int main() {
    N = read_int();
    M = N * N;
    for (int i = 1; i <= M; i ++) {
        b[i] = read_int();
    }
    sort(b + 1, b + 1 + M);
    m = 0;
    for (int i = 1; i <= M; i ++) {
        if (b[m] != b[i]) {
            b[++ m] = b[i];
            c[m] = 1;
        } else {
            c[m] ++;
        }
    }
    for (int i = N; i >= 1; i --) {
        for (; c[m] == 0; m --);
        a[i] = b[m];
        erase(a[i], 1);
        for (int j = i + 1; j <= N; j ++) {
            int t = gcd(a[i], a[j]);
            erase(t, 2);
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}