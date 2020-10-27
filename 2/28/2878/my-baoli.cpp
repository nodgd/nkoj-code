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

const int MAX_N = 400000 + 5;
const int MAX_SEG = 1 << 20 | 5;
const i64 INF64 = 1e18;

int N, n, Ty;
i64 lastans;
struct Vec2d {
    int x, y;
    inline bool operator < (const Vec2d &b) const {
        return x < b.x || x == b.x && y < b.y;
    }
} a[MAX_N];

inline i64 dot(int i, int j) {
    return 1ll * a[i].x * a[j].x + 1ll * a[i].y * a[j].y;
}
inline i64 cross(int i, int j) {
    return 1ll * a[i].x * a[j].y - 1ll * a[j].x * a[i].y;
}

int main() {
    N = read_int();
    do Ty = read_char();
    while (Ty < 'A');
    for (int i = 1; i <= N; i ++) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        int x, y, l, r;
        x = read_int();
        y = read_int();
        if (op == 'Q') {
            l = read_int();
            r = read_int();
        }
        if (Ty != 'E') {
            x ^= lastans & 0x7fffffff;
            y ^= lastans & 0x7fffffff;
            l ^= lastans & 0x7fffffff;
            r ^= lastans & 0x7fffffff;
        }
        if (op == 'A') {
            a[++ n] = (Vec2d) {x, y};
        } else {
            a[0] = (Vec2d) {x, y};
            lastans = -INF64;
            for (int j = l; j <= r; j ++) {
                lastans = max(lastans, dot(0, j));
            }
            printf("%lld\n", lastans);
        }
    }
    return 0;
}