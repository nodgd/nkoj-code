#include <stdio.h>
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

const int MAX_N = 100000 + 5;
const int MAX_Q = 1000000 + 5;
const int Bs = 322;

int N, Q;
int a[MAX_N], anext[MAX_N], alast[MAX_N];

struct Query {
    int l, r, vl, vr, id, bl;
    inline bool operator < (const Query &t) const {
        if (bl != t.bl) {
            return bl < t.bl;
        } else {
            return bl & 1 ^ r < t.r;
        }
    }
};

Query q[MAX_Q];
int qans[MAX_Q][2];

struct DataStructure {
    int res[2], l, r;
    int cnt[MAX_N], b[MAX_N][2], c[MAX_N][2];
    DataStructure() {
        l = 1;
    }
    inline void block_add(int x, register int t0, register int t1) {
        int xb = (x - 1) / Bs;
        b[xb][0] += t0;
        b[xb][1] += t1;
        c[x][0] += t0;
        c[x][1] += t1;
    }
    void block_query(int xl, int xr, int res[]) {
        int r0 = 0, r1 = 0;
        int xlb = (xl - 2 + Bs) / Bs;
        int xrb = xr / Bs - 1;
        int xL = xlb * Bs + 1;
        int xR = (xrb + 1) * Bs;
        if (xlb > xrb) {
            for (int i = xl; i <= xr; i ++) {
                r0 += c[i][0];
                r1 += c[i][1];
            }
        } else {
            for (int i = xlb; i <= xrb; i ++) {
                r0 += b[i][0];
                r1 += b[i][1];
            }
            for (int i = xl; i < xL; i ++) {
                r0 += c[i][0];
                r1 += c[i][1];
            }
            for (int i = xr; i > xR; i --) {
                r0 += c[i][0];
                r1 += c[i][1];
            }
        }
        res[0] = r0;
        res[1] = r1;
    }
    void move_to(int ql, int qr) {
        while (r < qr) {
            register int x = a[++ r];
            block_add(x, 1, ++ cnt[x] == 1);
        }
        while (l > ql) {
            register int x = a[-- l];
            block_add(x, 1, ++ cnt[x] == 1);
        }
        while (r > qr) {
            register int x = a[r --];
            block_add(x, -1, -(-- cnt[x] == 0));
        }
        while (l < ql) {
            register int x = a[l ++];
            block_add(x, -1, -(-- cnt[x] == 0));
        }
    }
};

DataStructure ds;

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= Q; i ++) {
        q[i].l = read_int();
        q[i].r = read_int();
        q[i].vl = read_int();
        q[i].vr = read_int();
        q[i].id = i;
        q[i].bl = (q[i].l - 1) / Bs;
    }
    sort(q + 1, q + 1 + Q);
    for (int i = 1; i <= Q; i ++) {
        ds.move_to(q[i].l, q[i].r);
        ds.block_query(q[i].vl, q[i].vr, qans[q[i].id]);
    }
    for (int i = 1; i <= Q; i ++) {
        write_int(qans[i][0]);
        write_char(' ');
        write_int(qans[i][1]);
        write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}