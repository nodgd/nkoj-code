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

const int MAX_N = 200000 + 5;
const int INF32 = 999999999;

int N, ans, a[MAX_N], b[MAX_N];
int f[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        b[i] = read_int();
    }
    for (int i = N; i >= 1; i --) {
        int tim = 0;
        for (int j = 0; j <= a[i]; j ++) {
            tim = max(tim, f[j] - j + a[i]);
        }
        tim += b[i];
        printf("i=%d,tim=%d\n", i, tim);
        ans = max(ans, tim);
        f[0] ++;
        for (int j = 0; j < a[i]; j ++) {
            f[j] = max(f[j], f[j + 1]);
        }
        f[a[i]] = max(f[a[i]], tim + 1);
    }
    printf("%d\n", ans);
    return 0;
}