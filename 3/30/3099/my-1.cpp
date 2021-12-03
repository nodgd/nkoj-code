#include <cstdio>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 16;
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

int main() {
    i64 N, a = 0, b = 0, aa, bb, x;
    for (N = read_int(); N --; ) {
        x = read_int();
        aa = a & ~x | ~a & ~b & x;
        bb = a & x | b & ~x;
        a = aa, b = bb;
    }
    printf("%lld\n", a);
    return 0;
}