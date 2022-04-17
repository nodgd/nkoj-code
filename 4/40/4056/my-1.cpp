#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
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

const int MAX_N = 100000 + 5;

int N, Q;
int a[MAX_N], al[MAX_N], ar[MAX_N], anext[MAX_N], alast[MAX_N];
int s[MAX_N], top;
int ql[MAX_N], qr[MAX_N], qnext[MAX_N], qlast[MAX_N];
i64 c0[MAX_N], c1[MAX_N], qans[MAX_N];

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        for (; top && a[s[top]] >= a[i]; top --) ar[s[top]] = i;
        al[i] = s[top], s[++ top] = i;
    }
    for (; top; top --) ar[s[top]] = N + 1;
    for (int i = 1; i <= N; i ++) {
        anext[i] = alast[al[i]], alast[al[i]] = i;
    }
    for (int i = 1; i <= Q; i ++) {
        ql[i] = read_int(), qr[i] = read_int();
        qnext[i] = qlast[ql[i]], qlast[ql[i]] = i;
    }
    for (int l = N; l >= 1; l --) {
        for (int i = alast[l]; i; i = anext[i]) {
            i64 t = 1ll * a[i] * (i - al[i]) * (ar[i] - i);
            for (int j = ar[i]; j <= N; j += j & -j) c0[j] += t;
        }
        for (int i = qlast[l]; i; i = qnext[i]) {
            i64 &t = qans[i];
            for (int j = qr[i]; j >= 1; j -= j & -j) t += c0[j];
        }
        
    }
    auto cmp_by_ar = [] (int i, int j) {
        return ar[i] > ar[j];
    };
    auto cmp_by_al = [] (int i, int j) {
        return al[i] < al[j];
    };
    top = 0;
    for (int l = N; l >= 1; l --) {
        for (; top && a[s[top]] > a[l]; top --);
        s[++ top] = l;
        c0[top] = c0[top - 1] + 1ll * a[l] * (ar[l] - l);
        c1[top] = c1[top - 1] + 1ll * a[l] * (ar[l] - l) * l;
        for (int i = qlast[l]; i; i = qnext[i]) {
            ar[0] = qr[i];
            int j = lower_bound(s + 1, s + 1 + top, 0, cmp_by_ar) - s - 1;
            qans[i] += (c1[top] - c1[j]) - (c0[top] - c0[j]) * (l - 1);
        }
        qlast[l] = 0;
    }
    for (int i = 1; i <= Q; i ++) {
        qnext[i] = qlast[qr[i]], qlast[qr[i]] = i;
    }
    top = 0;
    for (int r = 1; r <= N; r ++) {
        for (; top && a[s[top]] >= a[r]; top --);
        s[++ top] = r;
        c0[top] = c0[top - 1] + 1ll * a[r] * (r - al[r]);
        c1[top] = c1[top - 1] + 1ll * a[r] * (r - al[r]) * r;
        for (int i = qlast[r]; i; i = qnext[i]) {
            al[0] = ql[i];
            int j = lower_bound(s + 1, s + 1 + top, 0, cmp_by_al) - s - 1;
            qans[i] += (c0[top] - c0[j]) * (r + 1) - (c1[top] - c1[j]);
            qans[i] += (s[j] - ql[i] + 1ll) * (qr[i] - s[j] + 1ll) * a[s[j]];
        }
    }
    for (int i = 1; i <= Q; i ++) {
        write_int(qans[i]), write_char('\n');
    }
    write_flush();
    return 0;
}