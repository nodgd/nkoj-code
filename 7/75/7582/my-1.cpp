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

const int MAX_N = 200000 + 5;

int n, N, a[MAX_N];

inline int check(int x) {
    register int i = n, j = n;
    for (; i > 1 && (a[i] > x ^ a[i - 1] > x); i --);
    for (; j < N && (a[j] > x ^ a[j + 1] > x); j ++);
    return i == 1 && j == N ? a[1] > x : n - i <= j - n ? a[i] > x : a[j] > x;
}

int main() {
    n = read_int();
    N = n * 2 - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    int l = 1, r = N;
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    printf("%d\n", l);
    return 0;
}