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

const int MAX_N = 1000000 + 5;

int N;
i64 A, B, C, s[MAX_N], b[MAX_N], f[MAX_N];
int n, c[MAX_N];

int check_slope(int i, int j, i64 k) {
    i64 t = (s[j] - s[i]) * k - (b[j] - b[i]);
    return t > 0 ? 1 : t < 0 ? -1 : 0;
}
int check_cross(int i, int j, int k) {
    i64 t = (s[j] - s[i]) * (b[k] - b[i]) - (s[k] - s[i]) * (b[j] - b[i]);
    return t > 0 ? 1 : t < 0 ? -1 : 0;
}

int main() {
    N = read_int();
    A = read_int();
    B = read_int();
    C = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        s[i] = s[i - 1] + x;
    }
    c[n = 1] = 0;
    for (int i = 1, k = 1; i <= N; i ++) {
        for (; k < n && check_slope(c[k], c[k + 1], 2 * A * s[i]) < 0; k ++);
        int j = c[k];
        f[i] = f[j] + A * (s[i] - s[j]) * (s[i] - s[j]) + B * (s[i] - s[j]) + C;
        b[i] = f[i] + A * s[i] * s[i] - B * s[i];
        for (; k < n && check_cross(c[n - 1], c[n], i) > 0; n --);
        c[++ n] = i;
    }
    printf("%lld\n", f[N]);
    return 0;
}