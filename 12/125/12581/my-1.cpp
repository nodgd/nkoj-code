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
inline void write_int(i64 x) {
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

const int MAX_N = 250000 + 5;
const i64 INF64 = 2e18;

int T, N;
i64 ans, a[MAX_N];

void heap_shift_down(int i) {
    int j = i << 1;
    i64 t = a[i];
    while (j <= N) {
        if (j < N && a[j] > a[j + 1]) j ++;
        if (t > a[j]) {
            a[i] = a[j];
            i = j, j = i << 1;
        } else break;
    }
    a[i] = t;
}

int main() {
    for (T = read_int(); T --; ){
        N = read_int(), ans = 0;
        for (int i = 1; i <= N; i ++) {
            a[i] = read_int();
        }
        while (a[1] - ans > 0) {
            i64 a1 = a[1] - ans;
            i64 a2 = min(a[2], N >= 3 ? a[3] : INF64) - ans;
            i64 t = a2 / a1 * a1;
            ans += t;
            a[1] += t;
            heap_shift_down(1);
        }
        write_int(ans), write_char('\n');
    }
    write_flush();
    return 0;
}