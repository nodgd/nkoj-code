#include <stdio.h>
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

const int MAX_N = 100000 + 5;

int N, X, x[MAX_N];
i64 ans, c[MAX_N][2];
struct Vec2d {
    int x, y;
    inline bool operator < (const Vec2d &b) const {
        return y < b.y || y == b.y && x > b.x;
    }
} v[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        v[i].x = read_int();
        v[i].y = read_int();
        x[i] = v[i].x;
    }
    sort(x + 1, x + 1 + N);
    X = unique(x + 1, x + 1 + N) - x - 1;
    for (int i = 1; i <= N; i ++) {
        v[i].x = lower_bound(x + 1, x + 1 + X, v[i].x) - x;
    }
    sort(v + 1, v + 1 + N);
    for (int i = 1; i <= N; i ++) {
        i64 cnt = 0, sum = 0;
        for (int j = v[i].x - 1; j >= 1; j -= j & -j) {
            cnt += c[j][0];
            sum += c[j][1];
        }
        int xy = x[v[i].x] + v[i].y;
        ans += cnt * xy - sum;
        for (int j = v[i].x; j <= X; j += j & -j) {
            c[j][0] ++;
            c[j][1] += xy;
        }
    }
    printf("%lld\n", ans);
    return 0;
}