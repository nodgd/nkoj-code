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

int N, M;
int a[MAX_N], b[MAX_N], c[MAX_N], f[MAX_N], p[MAX_N], p_[MAX_N];

bool cmp_by_a(int i, int j) {
    return a[i] < a[j];
}
bool cmp_by_b(int i, int j) {
    return b[i] < b[j];
}

struct BIT {
    int s[MAX_N];
    void modify(int c, int v) {
        for (int j = c; j <= N; j += j & -j) {
            s[j] = s[j] < v ? v : s[j];
        }
    }
    void query_update(int c, int &v) {
        for (int j = c; j >= 1; j -= j & -j) {
            v = v < s[j] ? s[j] : v;
        }
    }
    void clear(int c) {
        for (int j = c; j <= N; j += j & -j) {
            s[j] = 0;
        }
    }
} B;

void solve(int L, int R) {
    if (L == R) {
        return;
    }
    int Mid = L + R >> 1;
    solve(L, Mid);
    for (int i = L; i <= R; i ++) {
        p[i] = i;
    }
    sort(p + L, p + Mid + 1, cmp_by_a);
    sort(p + Mid + 1, p + R + 1, cmp_by_b);
    for (int i = L, j = Mid + 1; i <= Mid || j <= R; ) {
        if (i <= Mid && (j > R || a[p[i]] <= b[p[j]])) {
            B.modify(c[p[i]], f[p[i]] + 1);
            i ++;
        } else {
            B.query_update(a[p[j]], f[p[j]]);
            j ++;
        }
    }
    for (int i = L; i <= Mid; i ++) {
        B.clear(c[p[i]]);
    }
    solve(Mid + 1, R);
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = b[i] = c[i] = read_int();
        f[i] = 1;
    }
    N ++;
    a[N] = N;
    b[N] = N;
    c[N] = N;
    for (int i = 1; i <= M; i ++) {
        int j = read_int();
        int x = read_int();
        b[j] = b[j] > x ? x : b[j];
        c[j] = c[j] < x ? x : c[j];
    }
    solve(1, N);
    printf("%d\n", f[N] - 1);
    return 0;
}