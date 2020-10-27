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

int main() {
    int T = read_int();
    while (T --) {
        int N = read_int();
        int res = 0;
        while (N --) {
            int x = read_int();
            x = (x & 7) == 7 ? x + 1 : (x & 7) == 0 ? x - 1 : x;
            res ^= x;
        }
        printf(res ? "First player wins.\n" : "Second player wins.\n");
    }
    return 0;
}