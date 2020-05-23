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

typedef long long i64;

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;

struct Vec {
    int x, y;
    Vec() { x = y = 0; }
    Vec(int x_, int y_) { x = x_; y = y_; }
    Vec operator + (const Vec &b) const { return Vec(x + b.x, y + b.y); }
    Vec operator - (const Vec &b) const { return Vec(x - b.x, y - b.y); }
    i64 operator * (const Vec &b) const { return 1ll * x * b.y - 1ll * b.x * y; }
    i64 operator % (const Vec &b) const { return 1ll * x * b.x + 1ll * y * b.y; }
    bool operator < (const Vec &b) const { return x < b.x || x == b.x && y < b.y; }
};

int M, N, Q;
Vec a[MAX_N], q;

int main() {
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 1) {
            N ++;
            a[N].x = read_int();
            a[N].y = read_int();
        } else if (op == 2) {
            int k = read_int();
            a[k].x = 0;
            a[k].y = 0;
        } else {
            q.x = read_int();
            q.y = read_int();
            i64 ans = 0;
            for (int i = 1; i <= N; i ++) {
                ans = max(ans, a[i] % q);
            }
            printf("%lld\n", ans);
        }
    }
    return 0;
}