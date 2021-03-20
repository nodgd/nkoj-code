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

int N, h[MAX_N];
long long ans;

int main() {
    N = read_int();
    for (int i = 1, t = 0, d = 0; i <= N; i ++) {
        h[i] = read_int();
        h[i] = max(0, h[i] - d);
        int s3 = min(t, h[i] / 3);
        int s2 = h[i] - s3 * 3 >> 1;
        int s1 = h[i] - s3 * 3 - s2 * 2;
        ans += s3 + s2 + s1;
        t = s3 * 2 + s2;
        d = s2 + s1 * 2;
    }
    printf("%lld\n", ans);
    return 0;
}