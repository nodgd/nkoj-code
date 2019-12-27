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
const int MAX_A = 1 << 17 | 5;
const int Bs = 150;

int N, Q, K;
int a[MAX_N];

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
    int l, r;
    i64 res;
    int cnt[MAX_A];
    DataStructure() {
        l = 1;
    }
    void move_to(int ql, int qr) {
        register i64 tmp_res = res;
        while (r < qr) {
            register int x = a[++ r];
            tmp_res += cnt[x ^ K];
            cnt[x] ++;
        }
        while (l > ql) {
            register int x = a[-- l];
            tmp_res += cnt[x ^ K];
            cnt[x] ++;
        }
        while (l < ql) {
            register int x = a[l ++];
            cnt[x] --;
            tmp_res -= cnt[x ^ K];
        }
        while (r > qr) {
            register int x = a[r --];
            cnt[x] --;
            tmp_res -= cnt[x ^ K];
        }
        res = tmp_res;
    }
};

DataStructure ds;

int main() {
    N = read_int();
    Q = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        a[i] ^= a[i - 1];
    }
    for (int i = 1; i <= Q; i ++) {
        q[i].l = read_int() - 1;
        q[i].r = read_int();
        q[i].id = i;
        q[i].bl = q[i].l / Bs;
    }
    sort(q + 1, q + 1 + Q);
    for (int i = 1; i <= Q; i ++) {
        ds.move_to(q[i].l, q[i].r);
        qans[q[i].id] = ds.res;
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", qans[i]);
    }
    return 0;
}