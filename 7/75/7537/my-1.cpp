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

const int MAX_N = 100000 + 5;

int N, C, a[MAX_N], b[MAX_N];

bool check(int K) {
    i64 n = 0, s = 0;
    for (int i = 1, j = 1; (N - i + 1) + (n - j + 1) > 1;) {
        int x = 0, K_ = i == 1 ? (N - 2) % (K - 1) + 2: K;
        for (int k = 1; k <= K_ && (i <= N || j <= n); k ++) {
            if (i <= N && (j > n || a[i] <= b[j])) {
                x += a[i ++];
            } else {
                x += b[j ++];
            }
        }
        s += x;
        b[++ n] = x;
    }
    return s <= C;
}

int main() {
    N = read_int(), C = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    sort(a + 1, a + N + 1);
    int l = 2, r = N;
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