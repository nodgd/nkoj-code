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

const int MAX_N = 100000 + 5;

int N, Q, O;
int Y, yr[MAX_N * 3];
i64 bc[MAX_N], ans[MAX_N];
struct Operation {
    int x, y, p, k;
    inline bool operator < (const Operation &o) const {
        return x < o.x || x == o.x && k < o.k;
    }
} o[MAX_N * 5];

inline void bit__add(int pos, int val) {
    pos = upper_bound(yr + 1, yr + 1 + Y, pos) - yr - 1;
    for (int j = pos; j <= Y; j += j & -j) {
        bc[j] += val;
    }
}
inline i64 bit__query(int pos) {
    i64 res = 0;
    pos = upper_bound(yr + 1, yr + 1 + Y, pos) - yr - 1;
    for (int j = pos; j >= 1 ; j -= j & -j) {
        res += bc[j];
    }
    return res;
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        int y = read_int();
        int p = read_int();
        o[++ O] = (Operation) {x, y, p, -i};
        yr[i] = y;
    }
    for (int i = 1; i <= Q; i ++) {
        int x1 = read_int();
        int y1 = read_int();
        int x2 = read_int();
        int y2 = read_int();
        o[++ O] = (Operation) {x2, y2, 1, i};
        o[++ O] = (Operation) {x1 - 1, y2, -1, i};
        o[++ O] = (Operation) {x2, y1 - 1, -1, i};
        o[++ O] = (Operation) {x1 - 1, y1 - 1, 1, i};
    }
    sort(yr + 1, yr + 1 + N);
    Y = unique(yr + 1, yr + 1 + N) - yr - 1;
    sort(o + 1, o + 1 + O);
    for (int i = 1; i <= O; i ++) {
        if (o[i].k < 0) {
            bit__add(o[i].y, o[i].p);
        } else {
            ans[o[i].k] += o[i].p * bit__query(o[i].y);
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", ans[i]);
    }
    return 0;
}