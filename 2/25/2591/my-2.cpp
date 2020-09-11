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
    const int MAX_N = 100000 + 5;
    static int N, M, S, LG;
    static int c[MAX_N];
    N = read_int();
    M = read_int();
    S = read_int();
    for (int i = 1; i <= N; i ++) {
        c[i] = i & -i;
    }
    for (LG = 0; (1 << LG + 1) <= N; LG ++);
    for (int i = N, L = S - 1; i >= 1; i --) {
        L = (L + M - 1) % i + 1;
        S = 0;
        for (int j = LG, t = L --; j >= 0; j --) {
            if ((S | 1 << j) <= N && t > c[S | 1 << j]) {
                t -= c[S | 1 << j];
                S |= 1 << j;
            }
        }
        printf("%d\n", ++ S);
        for (int j = S; j <= N; j += j & -j) {
            c[j] --;
        }
    }
    return 0;
}