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

typedef double f64;

const int MAX_N = 100 + 5;

struct Vec2d {
    f64 x, y;
};
inline f64 dis(const Vec2d &a, const Vec2d &b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

int N, M;
Vec2d a[MAX_N], b[MAX_N];
char e[MAX_N][MAX_N];
int lin[MAX_N], vis[MAX_N], vis_, ans;

int hungary(int u) {
    for (int v = 1; v <= M; v ++) {
        if (e[u][v] && vis[v] != vis_) {
            vis[v] = vis_;
            if (!lin[v] || hungary(lin[v])) {
                lin[v] = u;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int();
        a[i].y = read_int();
    }
    for (int j = 1; j <= M; j ++) {
        b[j].x = read_int();
        b[j].y = read_int();
    }
    for (int i = 1; i < N; i ++) {
        f64 d0 = dis(a[i], a[i + 1]);
        for (int j = 1; j <= M; j ++) {
            f64 d1 = dis(a[i], b[j]);
            f64 d2 = dis(a[i + 1], b[j]);
            if (d1 + d2 <= d0 * 2) {
                e[i][j] = 1;
            }
        }
    }
    for (int i = 1; i < N; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    printf("%d\n", ans + N);
    return 0;
}