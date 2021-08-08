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

const int MAX_N = 50000 + 5;
const int MAX_M = 200000 + 5;
const int Bs = 191;

int N, M;
int a[MAX_N];
long long ans[MAX_N];
struct Query {
    int r1, r2, b1, k;
    inline void init(int r1_, int r2_, int k_) {
        r1 = r1_, r2 = r2_, k = k_;
        if (r1 > r2) swap(r1, r2);
        b1 = (r1 - 1) / Bs + 1;
    }
} q[MAX_M];
inline bool cmp_by_b1(const Query &a, const Query &b) {
    if (a.b1 != b.b1) return a.b1 < b.b1;
    if (a.b1 & 1) return a.r2 < b.r2;
    return a.r2 > b.r2;
}

struct Data {
    int R1, R2, c[MAX_N];
    long long res;
    inline void push(int x) {
        res += c[x] ++ << 1 | 1;
    }
    inline void pop(int x) {
        res -= -- c[x] << 1 | 1;
    }
    void move_to(int r1, int r2) {
        for (; R1 < r1; push(a[++ R1]));
        for (; R2 < r2; push(a[++ R2]));
        for (; R1 > r1; pop(a[R1 --]));
        for (; R2 > r2; pop(a[R2 --]));
    }
} ds;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    M = read_int();
    for (int i = 1, j = 0; i <= M; i ++) {
        int l1 = read_int() - 1, r1 = read_int();
        int l2 = read_int() - 1, r2 = read_int();
        q[++ j].init(r1, r2, i);
        q[++ j].init(l1, r2, -i);
        q[++ j].init(r1, l2, -i);
        q[++ j].init(l1, l2, i);
    }
    sort(q + 1, q + 1 + (M << 2), cmp_by_b1);
    for (int i = 1; i <= M << 2; i ++) {
        ds.move_to(q[i].r1, q[i].r2);
        ans[abs(q[i].k)] += (q[i].k > 0 ? 1 : -1) * ds.res;
    }
    for (int i = 1; i <= M; i ++) {
        printf("%lld\n", ans[i] >> 1);
    }
    return 0;
}