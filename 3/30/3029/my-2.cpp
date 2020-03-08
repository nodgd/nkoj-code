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

const int MAX_N = 200000 + 5;

int N, V;
struct Child {
    int a, b;
    inline bool operator < (const Child &c) const {
        return b < c.b;
    }
} c[MAX_N];

int main() {
    N = read_int();
    V = read_int();
    for (int i = 1; i <= N; i ++) {
        c[i].a = read_int();
        c[i].b = read_int();
    }
    sort(c + 1, c + 1 + N);
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        if (1ll * c[i].b * i <= V) {
            ans = i;
        } else {
            break;
        }
    }
    printf("%d\n", ans);
    return 0;
}