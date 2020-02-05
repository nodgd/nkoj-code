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

const int MAX_N = 100000 + 5;
const int MAX_A = 1000000 + 5;

int N, A, C, a[MAX_N];
int cnt[MAX_A], pos[MAX_A][2];
int ans, ans_l, ans_r;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = max(A, a[i]);
        C = max(C, ++ cnt[a[i]]);
        if (!pos[a[i]][0]) {
            pos[a[i]][0] = i;
        }
        pos[a[i]][1] = i;
    }
    ans = N + 1;
    for (int i = 1; i <= A; i ++) {
        int t = pos[i][1] - pos[i][0] + 1;
        if (cnt[i] == C && (ans > t || ans == t && ans_l > pos[i][0])) {
            ans = t;
            ans_l = pos[i][0];
            ans_r = pos[i][1];
        }
    }
    printf("%d %d\n", ans_l, ans_r);
    return 0;
}