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

const int MAX_N = 100000 + 5;
const int Bs = 127;
const int INF32 = 999999999;

int N, Q, A;
int a[MAX_N], ar[MAX_N], al[MAX_N], alast[MAX_N];

struct Query {
    int l, r, id, bl;
    inline bool operator < (const Query &b) const {
        if (bl != b.bl) {
            return bl < b.bl;
        } else {
            return r < b.r;
        }
    }
};

Query q[MAX_N];
int qd[MAX_N][2];

struct DataStruct {
    int l, r, d[2];
    int p[MAX_N][2], tp[MAX_N][2];
    void clear() {
        d[0] = 0;
        d[1] = INF32;
        for (int i = 1; i <= A; i ++) {
            p[i][0] = 0;
            p[i][1] = 0;
        }
    }
    void real_move(int ql, int qr) {
        if (l < ql || qr < r) {
            clear();
            l = ql;
            r = ql - 1;
        }
        while (r < qr) {
            int x = a[++ r];
            if (p[x][0]) {
                d[0] = d[0] < r - p[x][0] ? r - p[x][0] : d[0];
                d[1] = d[1] > r - p[x][1] ? r - p[x][1] : d[1];
            } else {
                p[x][0] = r;
            }
            p[x][1] = r;
        }
        while (l > ql) {
            int x = a[-- l];
            if (p[x][1]) {
                d[0] = d[0] < p[x][1] - l ? p[x][1] - l : d[0];
                d[1] = d[1] > p[x][0] - l ? p[x][0] - l : d[1];
            } else {
                p[x][1] = l;
            }
            p[x][0] = l;
        }
    }
    void dont_move(int ql, int qr, int td[]) {
        td[0] = 0;
        td[1] = INF32;
        for (int i = ql; i <= qr; i ++) {
            int x = a[i];
            if (tp[x][0]) {
                td[0] = td[0] < i - tp[x][0] ? i - tp[x][0] : td[0];
                td[1] = td[1] > i - tp[x][1] ? i - tp[x][1] : td[1];
            } else {
                tp[x][0] = i;
            }
            tp[x][1] = i;
        }
        td[1] = td[1] > N ? 0 : td[1];
        for (int i = ql; i <= qr; i ++) {
            int x = a[i];
            tp[x][0] = 0;
            tp[x][1] = 0;
        }
    }
    void fake_move(int ql, int qr, int td[]) {
        td[0] = d[0];
        td[1] = d[1];
        for (int i = l - 1; i >= ql; i --) {
            int x = a[i];
            if (tp[x][1]) {
                td[0] = td[0] < tp[x][1] - i ? tp[x][1] - i : td[0];
                td[1] = td[1] > tp[x][0] - i ? tp[x][0] - i : td[1];
            } else {
                tp[x][1] = i;
            }
            if (p[x][1]) {
                td[0] = td[0] < p[x][1] - i ? p[x][1] - i : td[0];
                td[1] = td[1] > p[x][0] - i ? p[x][0] - i : td[1];
            }
            tp[x][0] = i;
        }
        for (int i = r + 1; i <= qr; i ++) {
            int x = a[i];
            if (tp[x][0]) {
                td[0] = td[0] < i - tp[x][0] ? i - tp[x][0] : td[0];
                td[1] = td[1] > i - tp[x][1] ? i - tp[x][1] : td[1];
            } else {
                tp[x][0] = i;
            }
            if (p[x][0]) {
                td[0] = td[0] < i - p[x][0] ? i - p[x][0] : td[0];
                td[1] = td[1] > i - p[x][1] ? i - p[x][1] : td[1];
            }
            tp[x][1] = i;
        }
        td[1] = td[1] > N ? 0 : td[1];
        for (int i = qr; i > r; i --) {
            int x = a[i];
            tp[x][0] = 0;
            tp[x][1] = 0;
        }
        for (int i = ql; i < l; i ++) {
            int x = a[i];
            tp[x][0] = 0;
            tp[x][1] = 0;
        }
    }
};

DataStruct ds;

void init_array() {
    for (int i = 1; i <= N; i ++) {
        ar[i] = a[i];
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    for (int i = 1; i <= N; i ++) {
        al[i] = alast[a[i]];
        alast[a[i]] = i;
    }
    for (int x = 1; x <= A; x ++) {
        alast[x] = 0;
    }
    for (int i = N; i >= 1; i --) {
        ar[i] = alast[a[i]];
        alast[a[i]] = i;
    }
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    init_array();
    for (int i = 1; i <= Q; i ++) {
        q[i].l = read_int();
        q[i].r = read_int();
        q[i].id = i;
        q[i].bl = (q[i].l - 1) / Bs;
    }
    sort(q + 1, q + 1 + Q);
    for (int i = 1; i <= Q; i ++) {
        int lbr = min((q[i].bl + 1) * Bs, N);
        if (q[i].r < lbr) {
            ds.dont_move(q[i].l, q[i].r, qd[q[i].id]);
        } else {
            ds.real_move(lbr, q[i].r);
            ds.fake_move(q[i].l, q[i].r, qd[q[i].id]);
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d %d\n", qd[i][0], qd[i][1]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}