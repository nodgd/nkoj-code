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
const int MAX_K = 100000 + 5;
const int MAX_C = 300 + 5;

int N, K, C, n;
vector<int> cv[MAX_C];
i64 f[2][MAX_K], s[MAX_K];

void dp(const i64 *f0, i64 *f1, int c, int il, int ir, int jl, int jr) {
    int i = il + ir >> 1, jm = -1;
    i64 &f1i = f1[i * c] = -1, t;
    for (int j = max(i - n, jl); j <= jr && j <= i; j ++) {
        if (f1i < (t = f0[j * c] + s[i - j])) {
            f1i = t, jm = j;
        }
    }
    if (il < i) dp(f0, f1, c, il, i - 1, jl, jm);
    if (i < ir) dp(f0, f1, c, i + 1, ir, jm, jr);
}

int main() {
    N = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        int c = read_int(), v = read_int();
        cv[c].push_back(v);
        C = C < c ? c : C;
    }
    i64 *f0 = f[0], *f1 = f[1];
    for (int c = 1; c <= C; c ++, swap(f0, f1)) {
        n = cv[c].size();
        if (!n) continue;
        sort(cv[c].begin(), cv[c].end(), greater<int>());
        n = min(n, K / c);
        for (int i = 1; i <= n; i ++) {
            s[i] = s[i - 1] + cv[c][i - 1];
        }
        for (int b = 0, k = K / c; b < c && b <= K; b ++) {
            k -= b + k * c > K;
            dp(f0 + b, f1 + b, c, 0, k, 0, k);
        }
    }
    for (int i = 1; i <= K; i ++) {
        printf("%lld%c", f0[i], i < K ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}