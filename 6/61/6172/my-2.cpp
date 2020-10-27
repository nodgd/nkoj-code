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

const int MAX_N = 500000 + 5;

int N, M, O;
int Y, yr[MAX_N];
int ai[MAX_N], qi[MAX_N];
int bc[MAX_N], ans[MAX_N];
struct Point {
    int x, y;
} a[MAX_N];
struct Query {
    int x1, y1, x2, y2, ans;
} q[MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int();
        a[i].y = read_int();
        yr[i] = a[i].y;
        ai[i] = i;
    }
    sort(yr + 1, yr + 1 + N);
    Y = unique(yr + 1, yr + 1 + N) - yr - 1;
    for (int i = 1; i <= N; i ++) {
        a[i].y = lower_bound(yr + 1, yr + 1 + Y, a[i].y) - yr;
    }
    for (int i = 1; i <= M; i ++) {
        q[i].x1 = read_int() - 1;
        q[i].y1 = read_int() - 1;
        q[i].x2 = read_int();
        q[i].y2 = read_int();
        q[i].y1 = upper_bound(yr + 1, yr + 1 + Y, q[i].y1) - yr - 1;
        q[i].y2 = upper_bound(yr + 1, yr + 1 + Y, q[i].y2) - yr - 1;
        qi[i] = i;
    }
    sort(ai + 1, ai + 1 + N, [&] (int i, int j) {
        return a[i].x < a[j].x;
    });
    sort(qi + 1, qi + 1 + M, [&] (int i, int j) {
        return q[i].x2 < q[j].x2;
    });
    for (int i = 1, j = 1; i <= N || j <= M; ) {
        if (i <= N && (j > M || a[ai[i]].x <= q[qi[j]].x2)) {
            int ii = ai[i ++];
            for (int k = a[ii].y; k <= Y; k += k & -k) {
                bc[k] ++;
            }
        } else {
            int jj = qi[j ++], res = 0;
            for (int k = q[jj].y2; k >= 1; k -= k & -k) {
                res += bc[k];
            }
            for (int k = q[jj].y1; k >= 1; k -= k & -k) {
                res -= bc[k];
            }
            q[jj].ans += res;
        }
    }
    sort(qi + 1, qi + 1 + M, [&] (int i, int j) {
        return q[i].x1 < q[j].x1;
    });
    for (int i = N, j = M; i >= 1 || j >= 1; ) {
        if (i >= 1 && (j < 1 || a[ai[i]].x > q[qi[j]].x1)) {
            int ii = ai[i --];
            for (int k = a[ii].y; k <= Y; k += k & -k) {
                bc[k] --;
            }
        } else {
            int jj = qi[j --], res = 0;
            for (int k = q[jj].y2; k >= 1; k -= k & -k) {
                res += bc[k];
            }
            for (int k = q[jj].y1; k >= 1; k -= k & -k) {
                res -= bc[k];
            }
            q[jj].ans -= res;
        }
    }
    for (int i = 1; i <= M; i ++) {
        write_int(q[i].ans), write_char('\n');
    }
    write_flush();
    return 0;
}