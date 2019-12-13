#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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

int N, M, D, c[MAX_N], sc[MAX_N], d[MAX_N];

bool check(int K) {
    d[0] = 0;
    int a = 0, b = 0;
    for (int i = 1; i <= N; i ++) {
        a += c[i];
        int db = min(a, K);
        b += db;
        a -= db;
        if (i > D && b < sc[i - D]) {
            return false;
        }
    }
    return true;
}

int main() {
    N = read_int();
    D = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        c[read_int()] ++;
    }
    for (int i = 1; i <= N; i ++) {
        sc[i] = sc[i - 1] + c[i];
    }
    int l = 1, r = M;
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%d\n", l);
    return 0;
}