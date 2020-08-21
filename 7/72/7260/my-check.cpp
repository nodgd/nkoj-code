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

int N, a[MAX_N];
long long ans2, ans3, ans4;

int main() {
    N = read_int();
    long long s = 0;
    for (int i = 1; i <= N; i ++) {
        int ai = read_int();
        ans2 += ai;
        ans3 += 1ll * i * ai;
        ans4 += (s + 1ll + s + ai) * ai / 2 * i;
        s += ai;
    }
    printf("%lld\n%lld\n%lld\n", ans2, ans3, ans4);
    return 0;
}