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

const int P = 1000000007;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    int inv6 = power_mod(6, P - 2);
    int inv4 = power_mod(4, P - 2);
    for (int T =  read_int(); T --; ) {
        int n = read_int(), p = read_int(), q = read_int();
        p = 1ll * p * power_mod(q, P - 2) % P;
        int p3 = 1ll * p * p % P * p % P;
        int p5 = 1ll * p3 * p % P * p % P;
        int p6 = 1ll * p5 * p % P;
        int c3 = n * (n - 1ll) * (n - 2ll) % P * inv6 % P;
        int c3_2 = 1ll * c3 * c3 % P;
        int c4 = c3 * (n - 3ll) % P * inv4 % P * 12 % P;
        int ans = 1ll * p3 * c3 % P;
        ans = (ans + 1ll * p5 * c4) % P;
        ans = (ans + 1ll * p6 * (c3_2 - c4 - c3 + P * 2ll)) % P;
        printf("%d\n", ans);
    }
    return 0;
}