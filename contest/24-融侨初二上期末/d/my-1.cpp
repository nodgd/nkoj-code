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

const int MAX_N = 500000 + 5;

int N;
int E, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
int dep[MAX_N], hei[MAX_N], f[MAX_N];

inline void add_edge(int x, int y, int z) {
    e[++ E].y = y;
    e[E].z = z;
    e[E].next = elast[x];
    elast[x] = E;
}

void dp(int u, int fa) {
    int s = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dep[v] = dep[u] + e[j].z;
            dp(v, u);
            hei[u] = max(hei[u], hei[v] + e[j].z);
            s = s == 0 || hei[s] < hei[v] ? v : s;
        }
    }
    if (!hei[u]) {
        f[u] = dep[u];
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            f[u] += f[v];
            if (v != s && hei[v] + e[j].z < dep[u]) {
                f[u] = f[u] - dep[u] + hei[v] + e[j].z;
            }
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        add_edge(x, y, z);
        add_edge(y, x, z);
    }
    dp(1, 0);
    printf("%d\n", f[1]);
    return 0;
}