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

int N, M;
int a[MAX_N], ap[MAX_N], af[MAX_N];
int b[MAX_N], bi[MAX_N], bj[MAX_N];
i64 ans[MAX_N], ans0;
int c[MAX_N];

inline void bit_add(int pos, int val) {
    for (register int j = pos; j <= N; j += j & -j) {
        c[j] += val;
    }
}
inline int bit_query(int pos) {
    register int res = 0;
    for (register int j = pos; j >= 1; j -= j & -j) {
        res += c[j];
    }
    return res;
}

void solve(int L, int R) {
    if (L == R) {
        return;
    }
    int Mid = L + R >> 1;
    solve(L, Mid);
    solve(Mid + 1, R);
    for (int i = L, j = Mid + 1; i <= Mid || j <= R;) {
        if (i <= Mid && (j > R || b[bi[i]] > b[bi[j]])) {
            bit_add(ap[b[bi[i ++]]], 1);
        } else {
            ans[bi[j ++]] += bit_query(ap[b[bi[j]]]);
        }
    }
    for (int i = L, j = Mid + 1; i <= Mid || j <= R;) {
        if (i <= Mid && (j > R || b[bi[i]] > b[bi[j]])) {
            bit_add(ap[b[bi[i ++]]], -1);
        } else {
            ans[bi[j ++]] += Mid - i + 1 - bit_query(ap[b[bi[j]]]);
        }
    }
    for (int i = L, j = Mid + 1, k = L; k <= R;) {
        if (i <= Mid && (j > R || b[bi[i]] > b[bi[j]])) {
            bj[k ++] = bi[i ++];
        } else {
            bj[k ++] = bi[j ++];
        }
    }
    for (int i = L; i <= R; i ++) {
        bi[i] = bj[i];
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ap[a[i]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        af[i] = i - 1 - bit_query(a[i]);
        bit_add(a[i], 1);
        ans[0] += af[i];
    }
    for (int i = 1; i <= N; i ++) {
        bit_add(a[i], -1);
        af[i] += bit_query(a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        b[i] = read_int();
        bi[i] = i;
    }
    solve(1, M);
    for (int i = 0; i < M; i ++) {
        if (i) {
            ans[i] = ans[i - 1] - af[ap[b[i]]] + ans[i];
        }
        printf("%lld\n", ans[i]);
    }
    return 0;
}