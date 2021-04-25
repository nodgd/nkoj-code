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

const int MAX_N = 5000000 + 5;

int T, N, q[MAX_N][2];
char is_prime[MAX_N];
int pn, prime[MAX_N >> 3];
int f[MAX_N];

void init_all() {
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            f[i] = 1;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= N; j ++) {
            is_prime[k] = 0;
            f[k] = f[i] + 1;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        f[i] += f[i - 1];
    }
}

int main() {
    T = read_int();
    for (int i = 1; i <= T; i ++) {
        q[i][0] = read_int(), q[i][1] = read_int();
        N = max(max(N, q[i][0]), q[i][1]);
    }
    init_all();
    for (int i = 1; i <= T; i ++) {
        int n = q[i][0], m = q[i][1];
        write_int(f[n] - f[m] - f[n - m] + 1), write_char('\n');
    }
    write_flush();
    return 0;
}