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
const int MAX_K = 200000 + 5;

int N, K, ans[MAX_N];

struct Point {
    int a, b, c, f;
} p[MAX_N], p_[MAX_N];
bool cmp_by_a(const Point &x, const Point &y) {
    return x.a < y.a || (x.a == y.a && (x.b < y.b || x.b == y.b && x.c < y.c));
}

struct BinaryIndexTree {
    int s[MAX_K];
    void add(int pos, int val) {
        for (int j = pos; j <= K; j += j & -j) {
            s[j] += val;
        }
    }
    int query_sum(int pos) {
        int res = 0;
        for (int j = pos; j >= 1; j -= j & -j) {
            res += s[j];
        }
        return res;
    }
    void clear(int pos) {
        for (int j = pos; j <= K; j += j & -j) {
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
    solve(Mid + 1, R);
    for (int i = L, j = Mid + 1; i <= Mid || j <= R;) {
        if (i <= Mid && (j > R || p[i].b <= p[j].b)) {
            B.add(p[i].c, 1);
            i ++;
        } else {
            p[j].f += B.query_sum(p[j].c);
            j ++;
        }
    }
    for (int i = L; i <= Mid; i ++) {
        B.clear(p[i].c);
    }
    for (int i = L, j = Mid + 1, k = L; k <= R; ) {
        if (i <= Mid && (j > R || p[i].b <= p[j].b)) {
            p_[k ++] = p[i ++];
        } else {
            p_[k ++] = p[j ++];
        }
    }
    for (int i = L; i <= R; i ++) {
        p[i] = p_[i];
    }
}

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i].a = read_int();
        p[i].b = read_int();
        p[i].c = read_int();
    }
    sort(p + 1, p + 1 + N, cmp_by_a);
    for (int i = N - 1; i >= 1; i --) {
        if (p[i].a == p[i + 1].a && p[i].b == p[i + 1].b & p[i].c == p[i + 1].c) {
            p[i].f = p[i + 1].f + 1;
        }
    }
    solve(1, N);
    for (int i = 1; i <= N; i ++) {
        ans[p[i].f] ++;
    }
    for (int i = 0; i < N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}