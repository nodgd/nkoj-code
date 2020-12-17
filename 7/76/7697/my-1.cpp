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

int N;
struct Point {
    i64 x, y;
    bool operator < (const Point &p) const {
        return x < p.x || x == p.x && y < p.y;
    }
} p[MAX_N];
int n, c[MAX_N];

int cross(int i, int j, int k) {
    i64 t = 1ll * (p[j].x - p[i].x) * (p[k].y - p[i].y) - 1ll * (p[k].x - p[i].x) * (p[j].y - p[i].y);
    return t > 0 ? 1 : t < 0 ? -1 : 0;
}

int main(int argc, char* argv[]) {
    if (argc == 3) {
        freopen(argv[1], "r", stdin);
        freopen(argv[2], "wb", stdout);
    }
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i].x = read_int();
        p[i].y = read_int();
        p[i].y -= p[i].x * p[i].x;
    }
    sort(p + 1, p + 1 + N);
    for (int i = 1; i <= N; i ++) {
        for (; n >= 2 && cross(c[n - 1], c[n], i) >= 0; n --);
        c[++ n] = i;
    }
    if (n >= 2 && p[c[1]].x == p[c[2]].x) {
        n --;
    }
    printf("%d ", n - 1);
    n = 0;
    for (int i = 1; i <= N; i ++) {
        for (; n >= 2 && cross(c[n - 1], c[n], i) <= 0; n --);
        c[++ n] = i;
    }
    if (n >= 2 && p[c[n - 1]].x == p[c[n]].x) {
        n --;
    }
    printf("%d\n", n - 1);
    return 0;
}