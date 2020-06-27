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
const int MAX_S = 1 << 15 | 5;
const int INF32 = 999;

int N, ans, a[MAX_N];
int c[20], n, b[20], fs[MAX_N], f[MAX_S];

int main() {
    N = read_int();
    for (int i = 1; i < N; i ++) {
        int x = read_int() + 1;
        int y = read_int() + 1;
        int z = read_int();
        a[x] ^= z;
        a[y] ^= z;
    }
    for (int i = 1; i <= N; i ++) {
        if (a[i]) {
            ans += c[a[i]];
            c[a[i]] ^= 1;
        }
    }
    for (int i = 1; i <= 15; i ++) {
        if (c[i]) {
            b[n ++] = i;
        }
    }
    for (int S = 1; S < 1 << n; S ++) {
        for (int i = 0; i < n; i ++) {
            if (S >> i & 1) {
                f[S] ++;
                fs[S] ^= b[i];
            }
        }
        if (fs[S]) {
            f[S] = INF32;
        } else {
            f[S] --;
            for (int T = S - 1 & S; T > S - T; T = T - 1 & S) {
                if (!fs[T] && f[S] > f[T] + f[S ^ T]) {
                    f[S] = f[T] + f[S ^ T];
                }
            }
        }
    }
    ans += f[(1 << n) - 1];
    printf("%d\n", ans);
    return 0;
}