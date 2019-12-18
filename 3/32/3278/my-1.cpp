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

typedef long long i64;

const int MAX_N = 100000 + 5;
const int Bs = 317;

int N, M, A;
int a[MAX_N], aa[MAX_N], dw[MAX_N];

struct Query {
    int l, r, id, bl;
    inline bool operator < (const Query &t) const {
        if (bl != t.bl) {
            return bl < t.bl;
        } else {
            return bl & 1 ^ r < t.r;
        }
    }
};

Query q[MAX_N];
i64 qans[MAX_N];

struct DataStructure {
    i64 ans;
    int l, r;
    int cnt[MAX_N];
    DataStructure() {
        l = 1;
    }
    i64 move_to(int ql, int qr) {
        while (r < qr) {
            int x = a[++ r];
            ans += 1ll * aa[x] * dw[++ cnt[x]];
        }
        while (l > ql) {
            int x = a[-- l];
            ans += 1ll * aa[x] * dw[++ cnt[x]];
        }
        while (l < ql) {
            int x = a[l ++];
            ans -= 1ll * aa[x] * dw[cnt[x] --];
        }
        while (r > qr) {
            int x = a[r --];
            ans -= 1ll * aa[x] * dw[cnt[x] --];
        }
        return ans;
    }
};

DataStructure ds;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        aa[i] = a[i];
    }
    sort(aa + 1, aa + 1 + N);
    A = unique(aa + 1, aa + 1 + N) - aa - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(aa + 1, aa + 1 + A, a[i]) - aa;
    }
    for (int i = 1, w = 0; i <= N; i ++) {
        dw[i] = read_int() - w;
        w += dw[i];
    }
    for (int i = 1; i <= M; i ++) {
        q[i].l = read_int();
        q[i].r = read_int();
        q[i].id = i;
        q[i].bl = (q[i].l - 1) / Bs;
    }
    sort(q + 1, q + 1 + M);
    for (int i = 1; i <= M; i ++) {
        qans[q[i].id] = ds.move_to(q[i].l, q[i].r);
    }
    for (int i = 1; i <= M; i ++) {
        printf("%lld\n", qans[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}