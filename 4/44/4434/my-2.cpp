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
const int MAX_M = 200 + 5;
const int MAX_Q = 200000 + 5;
const int P = 1000000007;

int Q, N, M;
struct Query {
    int n, m, k, i;
    bool operator < (const Query &b) const {
        return m < b.m;
    }
} q[MAX_Q];
int ans[MAX_Q];
int s[MAX_N][2], c[MAX_M];

int main() {
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int n = read_int(), a = read_int(), b = read_int();
        q[i] = (Query) {n - 1, a + b - 2, a - 1, i};
        N = max(N, n - 1);
        M = max(M, a + b - 2);
    }
    sort(q + 1, q + 1 + Q);
    s[0][0] = c[0] = 1;
    for (int k = 1, m = 0; k <= Q; k ++) {
        for (; m < q[k].m;) {
            m ++;
            int j = m & 1, j1 = ~m & 1;
            s[0][j] = 0;
            for (int i = 1; i <= N; i ++) {
                s[i][j] = (s[i - 1][j1] + (i - 1ll) * s[i - 1][j]) % P;
            }
            for (int i = m; i >= 1; i --) {
                c[i] += c[i - 1], c[i] -= c[i] >= P ? P : 0;
            }
        }
        ans[q[k].i] = 1ll * s[q[k].n][q[k].m & 1] * c[q[k].k] % P;
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}