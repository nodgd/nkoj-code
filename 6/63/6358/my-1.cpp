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

const int MAX_N = 1000000 + 5;

int N;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
i64 f[MAX_N], g[MAX_N], h[MAX_N];

inline void add_edge(int &j, int x, int y, int z) {
    e[j].y = y;
    e[j].z = z;
    e[j].next = elast[x];
    elast[x] = j ++;
}
void dp(int u, int fa) {
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y, w = e[j].z;
        if (v != fa) {
            dp(v, u);
            h[u] = max(h[u], h[v] + w);
            g[u] += g[v] + w * 2;
            f[u] += min(f[v] + w * 2, g[v] - h[v] + w);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        add_edge(j, x, y, z);
        add_edge(j, y, x, z);
    }
    dp(1, 0);
    printf("%lld\n", f[1]);
    return 0;
}