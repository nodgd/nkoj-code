#include <stdio.h>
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

const int MAX_N = 1 << 18 | 5;

int N, A, cnt[MAX_N], f[MAX_N], ans;

void dfs(int i, int fi) {
    ans = ans > fi ? fi : ans;
    if (i << 1 <= A) {
        dfs(i << 1, fi + N - cnt[i << 1] * 2);
    }
    if ((i << 1 | 1) <= A && cnt[i << 1 | 1] == N) {
        dfs(i << 1 | 1, f[i << 1 | 1]);
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int ai = read_int();
        A = max(A, ai);
        cnt[ai] ++;
    }
    for (int i = A; i >= 1; i --) {
        cnt[i] += cnt[i << 1] + cnt[i << 1 | 1];
        f[i] = f[i << 1] + f[i << 1 | 1] + cnt[i << 1] + cnt[i << 1 | 1];
    }
    ans = 999999999;
    dfs(1, f[1]);
    printf("%d\n", ans);
    return 0;
}