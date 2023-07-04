#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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

const i64 p[20] = {1, 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, };

i64 N, K, ans;
void dfs(int i, int t, i64 n) {
    if (i == 0) {
        ans += n * t;
    } else {
        dfs(i - 1, t, n);
        if (n >= p[i]) dfs(i - 1, -t, n / p[i]);
    }
}

int main() {
    for (int T = read_int(); T --; ) {
        N = read_int(), K = read_int();
        ans = 0, dfs(K, 1, N);
        ans += K - 1;
        printf("%lld\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}