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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 1000000 + 5;

int N;
i64 F, K;
int a[MAX_N], f[MAX_N], c[MAX_N], b[MAX_N];

int main() {
    N = read_int();
    for (int i = 1, t; i <= N; i ++) {
        a[i] = read_int(), t = 0;
        for (int j = a[i]; j <= N; j += j & -j) t += c[j];
        for (int j = a[i]; j >= 1; j -= j & -j) c[j] ++;
        F += t, f[a[i]] = t;
    }
    K = read_int();
    int l = 0, r = N, m;
    for (i64 k; l < r; ) {
        m = l + r + 1 >> 1, k = 0;
        for (int i = 1; i <= N; i ++) k += min(f[i], m);
        if (k <= K) l = m;
        else r = m - 1;
    }
    for (int i = 1; i <= N; i ++) {
        K -= min(f[i], l);
        f[i] = max(f[i] - l, 0);
        c[i] = i & -i;
    }
    for (m = 1; m << 1 <= N; m <<= 1);
    for (int i = 1; i <= N; i ++) {
        int p = 0;
        for (int j = m; j > 0; j >>= 1) {
            if (p + j <= N && f[i] >= c[p + j]) {
                f[i] -= c[p + j], p += j;
            }
        }
        for (a[++ p] = i; p <= N; p += p & -p) c[p] --;
    }
    for (int i = 1; i < N && K; i ++) {
        if (a[i] > a[i + 1]) {
            swap(a[i], a[i + 1]), K --;
        }
    }
    for (int i = 1; i <= N; i ++) {
        write_int(a[i]), write_char(i < N ? ' ' : '\n');
    }
    write_flush();
    for (int i = 1; i <= N; i ++) c[i] = 0;
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        for (int j = x; j <= N; j += j & -j) F -= c[j];
        for (int j = x; j >= 1; j -= j & -j) c[j] ++;
    }
    printf("%lld\n", F);
    printf("Zhong guo  shan dong zhuo 1an xiang!\n");
    return 0;
}