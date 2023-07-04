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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 300000 + 5;
const int S = 59049;    // 3 ^ 11

int N, M;
char a[MAX_N], b[S | 5];

int main() {
    N = read_int(), M = read_int();
    read_string(a + 1);
    for (int i = 1; i <= N; i ++) {
        a[i] -= '0';
    }
    for (int i = 0; i * 3 < S; i ++) {
        b[i * 3] = b[i];
        b[i * 3 + 1] = b[i] < 2 ? b[i] + 1 : 0;
        b[i * 3 + 2] = b[i] > 0 ? b[i] - 1 : 2;
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 1) {
            int k = read_int(), v = read_int();
            a[k] = v;
        } else {
            int l = read_int(), r = read_int(), p = read_int(), ans = 0;
            int p0 = p % S, p1 = p / S, t;
            for (; l <= r; p1 ++, p0 = 0) {
                for (; l <= r && p0 < S; l ++, p0 ++) {
                    t = b[p0] + b[p1];
                    ans += a[l] == (t < 3 ? t : t - 3);
                }
            }
            printf("%d\n", ans);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}