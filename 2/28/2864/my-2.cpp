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
const int MAX_M = 200000 + 5;
const int Bs = 288;
const int MAX_Bn = MAX_N / Bs + 5;

int N, M, Bn, a[MAX_N];
int b[MAX_N], ans[MAX_M];
struct Query {
    int l, r, id;
    bool operator < (const Query &q) const {
        return b[l] != b[q.l] ? b[l] < b[q.l] : r < q.r ^ b[l] & 1;
    }
} q[MAX_M];
struct Data {
    int l, r, xc[MAX_N], bc[MAX_Bn];
    inline void push(int x) {
        int c = ++ xc[x];
        bc[b[x]] += c == 1 ? 1 : c == 2 ? -1 : 0;
    }
    inline void pop(int x) {
        int c = -- xc[x];
        bc[b[x]] += c == 1 ? 1 : c == 0 ? -1 : 0;
    }
    int solve(int ql, int qr) {
        for (; r < qr; push(a[++ r]));
        for (; l > ql; push(a[-- l]));
        for (; r > qr; pop(a[r --]));
        for (; l < ql; pop(a[l ++]));
        int i;
        for (i = Bn - 1; i >= 0 && !bc[i]; i --);
        for (i = min(N, (i + 1) * Bs); i > 0 && xc[i] != 1; i --);
        return i;
    }
} d;

int main() {
    N = read_int();
    M = read_int();
    Bn = (N - 1) / Bs + 1;
    for (int i = 0; i < Bn; i ++) {
        for (int j = i * Bs + 1; j <= (i + 1) * Bs && j <= N; j ++) {
            b[j] = i;
        }
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        q[i].l = read_int();
        q[i].r = read_int();
        q[i].id = i;
    }
    sort(q + 1, q + 1 + M);
    d.l = 1;
    for (int i = 1; i <= M; i ++) {
        ans[q[i].id] = d.solve(q[i].l, q[i].r);
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d\n", ans[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}