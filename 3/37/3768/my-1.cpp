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

const int MAX_N = 300000 + 5;

int N, M;
int x[MAX_N], b[MAX_N], n, ans;
i64 K, s[MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        x[i] = read_int();
    }
    while (M --) {
        K = read_int();
        for (int i = 0; i <= N; i ++) {
            s[i] = s[i - 1] + x[i] - K; 
        }
        n = ans = 0;
        for (int i = 0; i <= N; i ++) {
            for (; n && s[b[n]] <= s[i]; n --);
            b[++ n] = i;
        }
        for (int i = 0, ii = 0, j = 1; i <= N; i ++) {
            if (s[ii] >= s[i]) {
                for (ii = i; j <= n && s[i] <= s[b[j]]; j ++) {
                    ans = max(ans, b[j] - i);
                }
            }
        }
        printf("%d%c", ans, M ? ' ' : '\n');
    }
    return 0;
}