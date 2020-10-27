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
const int INF32 = 1e9;

int N;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
struct Pair {
    int x, y;
    Pair(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
    bool operator < (const Pair &b) const {
        return x < b.x || x == b.x && y < b.y;
    }
    Pair operator + (const Pair &b) const {
        return Pair(min(x + b.x, INF32), min(y + b.y, INF32));
    }
} f[MAX_N][2];
Pair min(const Pair &a, const Pair &b) {
    return a < b ? a : b;
}

void dp(int u, int fa, int zfa) {
    Pair s0(0, 0), s1(INF32, INF32);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dp(v, u, e[j].z);
            Pair t0 = min(s0 + f[v][0], s1 + f[v][1]);
            Pair t1 = min(s0 + f[v][1], s1 + f[v][0]);
            s0 = t0, s1 = t1;
        }
    }
    f[u][0] = zfa == 1 ? Pair(INF32, INF32) : min(s0 + Pair(0, 0), s1 + Pair(1, 0));
    f[u][1] = zfa == 0 ? Pair(INF32, INF32) : min(s0 + Pair(1, 1), s1 + Pair(0, 1));
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = min(2, read_int() ^ read_int());
        e[j].y = y;
        e[j].z = z;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].z = z;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dp(1, 0, 0);
    printf("%d %d\n", f[1][0].x >> 1, f[1][0].y);
    return 0;
}