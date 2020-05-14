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

int N, M, a[MAX_N], pos[MAX_N];
i64 ans[MAX_N];
struct Event {
    int tim, val, pos;
} b[MAX_N], b_[MAX_N];

struct BIT {
    int s[MAX_N];
    inline void modify(int x, int v) {
        for (register int j = x; j <= N; j += j & -j) {
            s[j] += v;
        }
    }
    inline int query(int x) {
        register int res = 0;
        for (register int j = x; j >= 1; j -= j & -j) {
            res += s[j];
        }
        return res;
    }
} B;

void solve(int L, int R) {
    if (L == R) {
        return;
    }
    int Mid = L + R >> 1;
    solve(L, Mid);
    solve(Mid + 1, R);
    for (int i = L, j = Mid + 1; i <= Mid || j <= R; ) {
        if (i <= Mid && (j > R || b[i].pos <= b[j].pos)) {
            ans[b[i].tim] += j - Mid - 1 - B.query(b[i].val);
            i ++;
        } else {
            B.modify(b[j].val, 1);
            j ++;
        }
    }
    for (int i = L, j = Mid + 1, k = L; i <= Mid || j <= R; ) {
        if (i <= Mid && (j > R || b[i].pos <= b[j].pos)) {
            ans[b[i].tim] += B.query(b[i].val);
            b_[k ++] = b[i ++];
        } else {
            B.modify(b[j].val, -1);
            b_[k ++] = b[j ++];
        }
    }
    for (int i = L; i <= R; i ++) {
        b[i] = b_[i];
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        pos[a[i]] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int v = read_int();
        b[i].tim = i;
        b[i].val = v;
        b[i].pos = pos[v];
        pos[v] = 0;
    }
    for (int i = 1, t = N; i <= N; i ++) {
        if (pos[a[i]]) {
            b[t].tim = t;
            b[t].val = a[i];
            b[t].pos = i;
            t --;
        }
    }
    solve(1, N);
    for (int i = N; i >= 1; i --) {
        ans[i] += ans[i + 1];
    }
    for (int i = 1; i <= M; i ++) {
        printf("%lld\n", ans[i]);
    }
    return 0;
}
