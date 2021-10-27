#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;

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

const int MAX_N = 200000 + 5;

int N, Q, n;
int a[MAX_N], p[MAX_N], q[MAX_N], f[MAX_N];
i64 b[MAX_N][3];

int main() {
    n = N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        f[i] = read_int(), p[i] = i;
    }
    sort(p + 1, p + 1 + N, [] (int i, int j) {
        return f[i] < f[j];
    });
    for (int i = 1; i <= N; i ++) {
        a[i] = f[p[i]], f[p[i]] = 1, q[p[i]] = i;
        b[i][0] = b[i - 1][0] + 1;
        b[i][1] = b[i - 1][1] + a[i];
        b[i][2] = b[i - 1][2] + 1ll * a[i] * a[i];
    }
    for (int i = N; i >= 1; i --) {
        int j = i - (i & -i);
        b[i][0] -= b[j][0];
        b[i][1] -= b[j][1];
        b[i][2] -= b[j][2];
    }
    for (int i = 1; i <= Q; i ++) {
        if (1) {
            int k = q[read_int()];
            i64 t0 = f[k] *= -1, t1 = t0 * a[k], t2 = t1 * a[k];
            n += t0;
            for (int j = k; j <= N; j += j & -j) {
                b[j][0] += t0;
                b[j][1] += t1;
                b[j][2] += t2;
            }
        }
        if (1) {
            auto check = [] (int k, i64 m) {
                i64 t0 = 0, t1 = 0, t2 = 0;
                for (int j = k; j >= 1; j -= j & -j) {
                    t0 += b[j][0];
                    t1 += b[j][1];
                    t2 += b[j][2];
                }
                if (t0 <= 1) return true;
                i64 v = 1.0 * t1 / t0 + 0.5;
                i64 s1 = t1 + (n - t0) * v;
                i64 s2 = t2 + (n - t0) * v * v;
                return (i128)n * s2 - (i128)s1 * s1 <= (i128)n * n * m;
            };
            i64 m = read_int();
            int l = 0, r = N;
            while (l < r) {
                int mid = l + r + 1 >> 1;
                if (check(mid, m)) {
                    l = mid;
                } else {
                    r = mid - 1;
                }
            }
            r = n;
            for (int j = l; j >= 1; j -= j & -j) {
                r -= b[j][0];
            }
            write_int(r), write_char('\n');
        }
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}