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
const int P = 1000000007;

int N, ans, a[MAX_N];

int main() {
    N = read_int();
    for (int i = 1, s = 0; i <= N; i ++) {
        int ai = read_int();
        ans = (ans + (s + 1ll + s + ai) % P * ai % P * (P + 1 >> 1) % P * i) % P;
        s += ai, s -= s >= P ? P : 0;
    }
    printf("%d\n", ans);
    return 0;
}