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

const int MAX_N = 1000000 + 5;

int n, a[MAX_N], b[MAX_N], c[MAX_N], p[MAX_N], p_[MAX_N], s[MAX_N];
long long ans;

void solve(int L, int R) {
    if (L == R) return;
    int Mid = L + R >> 1;
    solve(L, Mid);
    solve(Mid + 1, R);
    for (int i = L, j = Mid + 1, k = L; k <= R;) {
        if (i <= Mid && (j > R || b[p[i]] < b[p[j]])) {
            for (int t = c[p[i]]; t <= n; t += t & -t) {
                s[t] ++;
            }
            p_[k ++] = p[i ++];
        } else {
            for (int t = c[p[j]]; t >= 1; t -= t & -t) {
                ans += s[t];
            }
            p_[k ++] = p[j ++];
        }
    }
    for (int i = L; i <= Mid; i ++) {
        for (int t = c[p[i]]; t <= n; t += t & -t) {
            s[t] = 0;
        }
    }
    for (int i = L; i <= R; i ++) p[i] = p_[i];
}

int main() {
    n = read_int();
    for (int i = 1; i <= n; a[i ++] = read_int());
    for (int i = 1; i <= n; b[i ++] = read_int());
    for (int i = 1; i <= n; c[i ++] = read_int());
    for (int i = 1; i <= n; i ++) p[a[i]] = i;
    solve(1, n);
    printf("%lld\n", ans);
    return 0;
}