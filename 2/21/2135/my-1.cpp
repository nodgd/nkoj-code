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

int N, M, ans;
int depth[MAX_N], xsum[MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        depth[i] = depth[fa] + 1;
    }
    for (int i = 1; i <= N; i ++) {
        int a = read_int();
        xsum[depth[i]] ^= a;
    }
    for (int d = 0; d < N; d ++) {
        ans ^= M & d ^ d ? 0 : xsum[d];
    }
    printf("%d\n", ans);
    return 0;
}