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

int N;
int f[4];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        if (x == 1) {
            f[3] = max(f[3], f[2] + 1);
            f[2] = max(f[2] + 1, f[1] + 1);
            f[1] = max(f[1], f[0] + 1);
            f[0] = f[0] + 1;
        } else {
            f[3] = max(f[3] + 1, f[2] + 1);
            f[2] = max(f[2], f[1] + 1);
            f[1] = max(f[1] + 1, f[0] + 1);
            f[0] = f[0];
        }
    }
    f[3] = max(f[3], max(f[2], max(f[1], f[0])));
    printf("%d\n", f[3]);
    return 0;
}