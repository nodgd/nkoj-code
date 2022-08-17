#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef double f64;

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

const int MAX_N = 500000 + 5;

int N;
struct Pair {
    int a, b, i;
    inline bool operator < (const Pair &t) const {
        i64 _ = 1ll * a * t.b - 1ll * b * t.a;
        return _ > 0 || _ == 0 && i < t.i;
    }
};
Pair v[MAX_N];
int LG, p[MAX_N];
i64 SA, SB, sa[MAX_N], sb[MAX_N];
f64 ans[MAX_N];

inline void write_f64(f64 x) {
    i64 y = x, z = 0;
    write_int(y), x -= y;
    write_char('.');
    for (int i = 1; i <= 7; i ++) {
        x *= 10, z = x, x -= z;
        write_char('0' + z);
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        v[i].a = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        v[i].b = read_int(), v[i].i = i;
        if (v[i].a < 0 || !v[i].a && v[i].b < 0) {
            v[i].a = -v[i].a, v[i].b = -v[i].b;
        }
    }
    sort(v + 1, v + 1 + N);
    for (int i = 1; i <= N; i ++) {
        p[v[i].i] = i;
    }
    for (LG = 0; 1 << LG + 1 <= N; LG ++);
    for (int i = 1; i <= N; i ++) {
        int pi = p[i], a = v[pi].a, b = v[pi].b, pm = 0;
        SA += a, SB += b;
        for (int j = pi; j <= N; j += j & -j) {
            sa[j] += a, sb[j] += b;
        }
        i64 la = SA + 1 >> 1, lb = 0;
        for (int d = 1 << LG; d >= 1; d >>= 1) {
            if (pm + d <= N && sa[pm + d] < la) {
                pm += d, la -= sa[pm], lb += sb[pm];
            }
        }
        la = (SA + 1 >> 1) - la, pm ++;
        f64 x = -1.0 * v[pm].b / v[pm].a;
        f64 ans = (SA - la) * x + (SB - lb) - la * x - lb;
        write_f64(ans), write_char('\n');
    }
    write_flush();
    return 0;
}