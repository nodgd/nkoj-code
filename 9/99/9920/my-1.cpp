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

const int MAX_N = 10000 + 5;

int N, M, K, X;
struct Tree {
    int a, b, h, d;
} tr[MAX_N];
int c[MAX_N], cr[MAX_N], p[MAX_N], q[MAX_N];

void quick_sort(int w[], int l, int r) {
    int i = l, j = r, m = tr[w[l + r >> 1]].h, t;
    while (i <= j) {
        for (; tr[w[i]].h > m; i ++);
        for (; m > tr[w[j]].h; j --);
        if (i <= j) {
            t = w[i], w[i] = w[j], w[j] = t;
            i ++, j --;
        }
    }
    if (l < j) quick_sort(w, l, j);
    if (i < r) quick_sort(w, i, r);
}
int get_right(int i) {
    int j, k;
    for (k = i; cr[k] != k; k = cr[k]);
    for (; i != k; j = cr[i], cr[i] = k, i = j);
    return k;
}
int main() {
    N = read_int(), M = read_int(), K = read_int(), X = read_int();
    for (int i = 1; i <= N; i ++) {
        tr[i].a = read_int(), tr[i].b = read_int();
        tr[i].h = tr[i].a + tr[i].b * M, tr[i].d = 1, p[i] = i;
    }
    quick_sort(p, 1, N);
    for (int i = 1; i <= M + 1; i ++) {
        c[i] = K, cr[i] = i;
    }
    for (int ph = 1, qh = 0, qt = 0; ; ) {
        int i = ph <= N && (qh == qt || tr[p[ph]].h >= tr[q[qh]].h) ? p[ph ++] : q[qh ++];
        qh -= qh >= MAX_N ? MAX_N : 0;
        int t = tr[i].b ? max(1, (tr[i].d * X - tr[i].a + tr[i].b - 1) / tr[i].b) : tr[i].h >= X ? 1 : M + 1;
        if (t > M || (t = get_right(t)) > M) printf("%d\n", tr[i].h), exit(0);
        if (!-- c[t]) cr[t] = t + 1;
        tr[i].d ++, tr[i].h -= X, q[qt ++] = i;
        qt -= qt >= MAX_N ? MAX_N : 0;
    }
    return 0;
}