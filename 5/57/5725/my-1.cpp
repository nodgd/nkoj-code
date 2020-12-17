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

const int MAX_N = 100000 + 5;

int N, Q, X;
int r[MAX_N];

int main() {
    X = read_int();
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        r[i] = read_int();
    }
    Q = read_int();
    int o = 0, d = 0, u = X;
    for (int i = 1, j = 1; i <= Q; i ++) {
        int t = read_int();
        int a = read_int();
        for (; j <= N && r[j] <= t; j ++) {
            int s = r[j] - r[j - 1];
            s = j & 1 ? -s : s;
            o += s;
            d = max(min(d + s, X), 0);
            u = max(min(u + s, X), 0);
        }
        a = max(min(a + o, u), d);
        int s = t - r[j - 1];
        s = j & 1 ? -s : s;
        a = max(min(a + s, X), 0);
        printf("%d\n", a);
    }
    return 0;
}