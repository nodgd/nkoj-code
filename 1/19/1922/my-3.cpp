#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    register int x = 0;
    register char ch = read_char(), flag = 0;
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
inline void write_int(register int x) {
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

const int MAX_N = 2 << 20;
const int MAX_M = 1 << 20;
const int MAX_A = 3 << 20;
const int OFFSET = 1000000000;

int N, M, A, LG;
int a0[MAX_N], a[MAX_A], b[MAX_A], c[MAX_A];
int qt[MAX_M], qv[MAX_M];

void radix_sort(int x[], int n) {
    static int y[MAX_A], rc[1 << 16];
    for (register int i = 1; i <= n; i ++) rc[x[i] & 0xffff] ++;
    for (register int i = 1; i < 1 << 16; i ++) rc[i] += rc[i - 1];
    for (register int i = n; i >= 1; i --) y[rc[x[i] & 0xffff] --] = x[i];
    for (register int i = 0; i < 1 << 16; i ++) rc[i] = 0;
    for (register int i = 1; i <= n; i ++) rc[y[i] >> 16] ++;
    for (register int i = 1; i < 1 << 16; i ++) rc[i] += rc[i - 1];
    for (register int i = n; i >= 1; i --) x[rc[y[i] >> 16] --] = y[i];
    for (register int i = 0; i < 1 << 16; i ++) rc[i] = 0;
}
void quick_unique(int x[], int &n) {
    if (n > 1) {
        register int m = 1;
        for (register int i = 2; i <= n; i ++) {
            if (x[i] != x[m]) {
                x[++ m] = x[i];
            }
        }
        n = m;
    }
}
int binary_search(int val) {
    register int l = 1, r = A;
    while (l < r ) {
        register int mid = l + r >> 1;
        if (a[mid] < val) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    return l;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a0[i] = read_int() + OFFSET;
    }
    radix_sort(a0, N);
    quick_unique(a0, N);
    for (int i = 1; i <= N; i ++) {
        a[i] = a0[i];
    }
    A = N;
    for (register int i = 1; i <= M; i ++) {
        qt[i] = read_int();
        qv[i] = read_int();
        if (qt[i] <= 2) {
            qv[i] += OFFSET;
            if (qt[i] == 1) {
                a[++ A] = qv[i];
            }
        }
    }
    radix_sort(a, A);
    quick_unique(a, A);

    for (register int i = 1, j = 1; i <= A; i ++) {
        c[i] = c[i - 1];
        if (a[i] == a0[j]) {
            b[i] = 1;
            c[i] ++;
            j ++;
        }
    }
    for (register int i = A; i >= 1; i --) {
        c[i] -= c[i & i - 1];
    }
    for (LG = 25; 1 << LG > A; LG --);

    for (register int i = 1, k; i <= M; i ++) {
        if (qt[i] == 3) {
            register int y = 0;
            k = qv[i];
            if (k <= N) {
                for (register int j = LG; j >= 0; j --) {
                    if ((y | 1 << j) <= A && k > c[y | 1 << j]) {
                        k -= c[y | 1 << j];
                        y += 1 << j;
                    }
                }
                write_int(a[y + 1] - OFFSET);
            } else {
                write_char('0');
            }
            write_char('\n');
        } else if (k = binary_search(qv[i])) {
            if (qt[i] == 1 && !b[k]) {
                N ++;
                b[k] = 1;
                for (; k <= A; k += k & -k) {
                    c[k] ++;
                }
            } else if (qt[i] == 2 && a[k] == qv[i] && b[k]) {
                N --;
                b[k] = 0;
                for (; k <= A; k += k & -k) {
                    c[k] --;
                }
            }
        }
    }
    write_flush();
    return 0;
}