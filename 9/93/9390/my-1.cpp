#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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

const int MAX_N = 1000000 + 5;

int N, a[MAX_N], b[MAX_N];
i64 M, s[MAX_N];

int check(int f) {
    i64 m = 0;
    for (int i = 1; i <= N; i ++) {
        b[i] = a[i];
        if (i > 1 && b[i] > b[i - 1] + f) {
            m += b[i] - b[i - 1] - f;
            b[i] = b[i - 1] + f;
        }
    }
    s[N] = b[N];
    for (int i = N - 1; i >= 1; i --) {
        if (b[i] > b[i + 1] + f) {
            m += b[i] - b[i + 1] - f;
            b[i] = b[i + 1] + f;
        }
        s[i] = s[i + 1] + b[i];
    }
    for (int i = 1, l = 1, r = 1; i <= N; i ++) {
        for (; l < i && b[l] <= 1ll * (i - l) * f; l ++);
        for (; r < N && b[r + 1] >= 1ll * (r + 1 - i) * f; r ++);
        i64 t = m + s[l] - s[r + 1] - ((r - i + 1ll) * (r - i) / 2 + (i - l + 1ll) * (i - l) / 2) * f;
        if (t <= M) return i;
    }
    return 0;
}

int main() {
    N = read_int(), M = read_int();
    int l = 0, r = 0, m;
    for (int i = 1; i <= N; i ++) r = max(r, a[i] = read_int());
    for (; l < r; check(m = l + r >> 1) ? r = m : l = m + 1);
    printf("%d %d\n", check(l), l);
    return 0;
}