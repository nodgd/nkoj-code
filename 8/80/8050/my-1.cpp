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
const int Bs = 337;
const int MAX_B = MAX_N / Bs + 5;

int N, Q, A, D;
int a[MAX_N], ar[MAX_N], ac[MAX_N];
int Bn, bi[MAX_N], bc[MAX_B + 5];
i64 slu[MAX_N], sld[MAX_N], ans[MAX_N];
struct Query {
    int l, r, id, bl;
    i64 d;
    inline bool operator < (const Query &t) const {
        if (bl != t.bl) return bl < t.bl;
        else if (~bl & 1) return r < t.r;
        else return r > t.r;
    }
} q[MAX_N];
int dlast[MAX_N];
struct Delta {
    int p, l, r, k, f, next;
    void set(int p_, int l_, int r_, int k_, int f_) {
        p = p_, l = l_, r = r_, k = k_, f = f_;
    }
} d[MAX_N << 1];

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        ar[i] = a[i] = read_int();
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
        for (int j = a[i] + 1; j <= A; j += j & -j) slu[i] += ac[j];
        for (int j = a[i]; j >= 1; j -= j & -j) ac[j] ++;
        slu[i] += slu[i - 1];
    }
    for (int i = 1; i <= A; i ++) ac[i] = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = a[i] - 1; j >= 1; j -= j & -j) sld[i] += ac[j];
        for (int j = a[i]; j <= A; j += j & -j) ac[j] ++;
        sld[i] += sld[i - 1];
    }
    for (int i = 1; i <= Q; i ++) {
        q[i].l = read_int(), q[i].r = read_int();
        q[i].id = i, q[i].bl = (q[i].l - 1) / Bs;
    }
    sort(q + 1, q + 1 + Q);
    int ml = 1, mr = 0;
    for (int i = 1; i <= Q; i ++) {
        int ql = q[i].l, qr = q[i].r;
        if (mr < qr) {
            q[i].d += slu[qr] - slu[mr];
            d[++ D].set(ml - 1, mr + 1, qr, i, -1);
            mr = qr;
        }
        if (ml > ql) {
            q[i].d -= sld[ml - 1] - sld[ql - 1];
            d[++ D].set(mr, ql, ml - 1, i, 1);
            ml = ql;
        }
        if (mr > qr) {
            q[i].d -= slu[mr] - slu[qr];
            d[++ D].set(ml - 1, qr + 1, mr, i, 1);
            mr = qr;
        }
        if (ml < ql) {
            q[i].d += sld[ql - 1] - sld[ml - 1];
            d[++ D].set(mr, ml, ql - 1, i, -1);
            ml = ql;
        }
    }
    for (int i = 1; i <= D; i ++) {
        d[i].next = dlast[d[i].p];
        dlast[d[i].p] = i;
    }
    for (int i = 1; i <= A; i ++) ac[i] = 0;
    Bn = (A - 1) / Bs + 1;
    for (int i = 0; i < Bn; i ++) {
        int xl = i * Bs + 1, xr = min(A, (i + 1) * Bs);
        for (int j = xl; j <= xr; j ++) bi[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        if (1) {
            int x = a[i], xb = bi[x], xr = min(A, (xb + 1) * Bs);
            for (int j = x; j <= xr; j ++) ac[j] ++;
            for (int j = xb; j < Bn; j ++) bc[j] ++;
        }
        for (int k = dlast[i]; k; k = d[k].next) {
            i64 res = 0;
            if (i < d[k].r) {
                for (int j = d[k].l; j <= d[k].r; j ++) {
                    int x = a[j], xb = bi[x];
                    res += i - ac[x] - (xb ? bc[xb - 1] : 0);
                }
            } else {
                for (int j = d[k].l; j <= d[k].r; j ++) {
                    int x = a[j] - 1, xb = bi[x];
                    res += x ? ac[x] + (xb ? bc[xb - 1] : 0) : 0;
                }
            }
            q[d[k].k].d += d[k].f * res;
        }
    }
    for (int i = 1; i <= Q; i ++) {
        ans[q[i].id] = ans[q[i - 1].id] + q[i].d;
    }
    for (int i = 1; i <= Q; i ++) {
        write_int(ans[i]), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}