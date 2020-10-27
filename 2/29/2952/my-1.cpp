#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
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

const int MAX_N = 100000 + 5;
const int MAX_T = 6000000 + 5;

int N, T;
struct Point {
    i64 x, y;
    inline Point fath() const {
        return x < y ? (Point) {x, y % x ? y % x : x} : (Point) {x % y ? x % y : y, y};
    }
    inline i64 operator - (const Point &p) const {
        return x == p.x ? (y - p.y) / x : (x - p.x) / y;
    }
    inline bool operator == (const Point &p) const {
        return x == p.x && y == p.y;
    }
    inline bool operator < (const Point &p) const {
        return x < p.x || x == p.x && y < p.y;
    }
} a[MAX_N], b[MAX_T];
int fath[MAX_T], son[MAX_T][2], siz[MAX_T];
i64 ans;

void dfs(int i) {
    if (son[i][0]) dfs(son[i][0]);
    if (son[i][1]) dfs(son[i][1]);
    siz[i] += siz[son[i][0]] + siz[son[i][1]];
    ans += abs(siz[i]) * (b[i] - b[fath[i]]);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N << 1; i ++) {
        a[i].x = read_int(), a[i].y = read_int();
        for (Point p = a[i]; p.x != p.y; b[++ T] = p, p = p.fath());
    }
    b[T + 1] = b[T].fath();
    sort(b + 1, b + 1 + ++ T);
    T = unique(b + 1, b + 1 + T) - b - 1;
    for (int i = 2; i <= T; i ++) {
        int j = lower_bound(b + 1, b + i, b[i].fath()) - b;
        int c = b[i].x > b[i].y;
        fath[i] = son[j][c] ? son[j][c] : j;
        son[fath[i]][c] = son[j][c] = i;
    }
    for (int i = T; i >= 1; i --) {
        son[fath[i]][b[i].x > b[i].y] = i;
    }
    for (int i = 1; i <= N << 1; i ++) {
        siz[lower_bound(b + 1, b + 1 + T, a[i]) - b] += i <= N ? 1 : -1;
    }
    dfs(1);
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}