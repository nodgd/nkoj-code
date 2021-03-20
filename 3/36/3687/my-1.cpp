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
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = (x * 10ll + (ch - '0')) % 1000000006;
    }
}


int main() {
    int a = 2, b = read_int(), c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % 1000000007 : c;
        a = 1ll * a * a % 1000000007;
    }
    printf("%d\n", c);
    return 0;
}