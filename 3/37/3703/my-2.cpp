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

const int MAX_N = 50000 + 5;
const int MAX_Q = 200000 + 5;
const int Bs = 100;

int N, Q, A;
int a[MAX_N], ar[MAX_N];

struct Query {
    int l, r, id, bl;
    inline bool operator < (const Query &b) const {
        if (bl != b.bl) {
            return bl < b.bl;
        } else {
            return bl & 1 ^ r < b.r;
        }
    }
};

Query q[MAX_Q];
int qans[MAX_Q];

struct DataStruct {
    int res, l, r;
    int cnt[MAX_N];
    DataStruct() : l(1) {
    }
    inline void push(int x) {
        res += !cnt[x] ++;
    }
    inline void pop(int x) {
        res -= !-- cnt[x];
    }
};

DataStruct ds;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ar[i] = a[i];
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        q[i].l = read_int();
        q[i].r = read_int();
        q[i].id = i;
        q[i].bl = (q[i].l - 1) / Bs + 1;
    }
    sort(q + 1, q + 1 + Q);
    for (int i = 1; i <= Q; i ++) {
        int l = q[i].l;
        int r = q[i].r;
        while (ds.r < r) {
            ds.push(a[++ ds.r]);
        }
        while (ds.l > l) {
            ds.push(a[-- ds.l]);
        }
        while (ds.l < l) {
            ds.pop(a[ds.l ++]);
        }
        while (ds.r > r) {
            ds.pop(a[ds.r --]);
        }
        qans[q[i].id] = ds.res;
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qans[i]);
    }
    return 0;
}