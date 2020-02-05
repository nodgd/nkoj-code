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

int N, A, cnt[MAX_N], ans[MAX_N], Ans;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int ai = read_int();
        A = A < ai ? ai : A;
        cnt[ai] ++;
    }
    for (int i = A >> 1; i >= 1; i --) {
        cnt[i] += cnt[i << 1] + cnt[i << 1 | 1];
        ans[i] = ans[i << 1] + ans[i << 1 | 1] + cnt[i << 1] + cnt[i << 1 | 1];
    }
    Ans = ans[1];
    for (int i = 2; i <= A; i ++) {
        if ((i & 1) && cnt[i] != N) {
            ans[i] = 999999999;
        } else {
            ans[i] = ans[i >> 1] - cnt[i] + (N - cnt[i]);
        }
        Ans = min(Ans, ans[i]);
    }
    printf("%d\n", Ans);
    return 0;
}