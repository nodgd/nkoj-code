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

typedef long long i64;

const int MAX_N = 50000 + 5;
const int Bs = 191;

int N, M, Q;
int a[MAX_N], qi[MAX_N];
struct Query {
    int l, r, bl;
    i64 ans;
} q[MAX_N];
struct DataStructure {
    int l, r, cnt[MAX_N];
    i64 ans;
    DataStructure() {
        l = 1, r = 0;
    }
    inline void push(int x) {
        ans += cnt[x] ++ << 1 | 1;
    }
    inline void pop(int x) {
        ans -= -- cnt[x] << 1 | 1;
    }
    void move_to(int ql, int qr) {
        for (; r < qr; push(a[++ r]));
        for (; l > ql; push(a[-- l]));
        for (; r > qr; pop(a[r --]));
        for (; l < ql; pop(a[l ++]));
    }

} ds;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        q[i].l = read_int();
        q[i].r = read_int();
        q[i].bl = (q[i].l - 1) / Bs;
        qi[i] = i;
    }
    sort(qi + 1, qi + 1 + Q, [&] (int i, int j) {
        return q[i].bl < q[j].bl || q[i].bl == q[j].bl && (q[i].bl & 1 ^ q[i].r < q[j].r);
    });
    for (int ii = 1; ii <= Q; ii ++) {
        int i = qi[ii];
        ds.move_to(q[i].l, q[i].r);
        q[i].ans = ds.ans;
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", q[i].ans);
    }
    return 0;
}