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
const int INF32 = 2e9;

int N;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
int ans, f[MAX_N][2], g[MAX_N][2];

void dp_inside(int u, int fa) {
    f[u][0] = 0;
    f[u][1] = -INF32;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dp_inside(v, u);
            int t = max(f[v][1] + e[j].z, f[v][0]);
            f[u][0] += t;
            f[u][1] = max(f[u][1], f[v][0] + e[j].z - t);
        }
    }
    f[u][1] += f[u][0];
}
void dp_outside(int u, int fa)  {
    int res = max(max(f[u][0] + g[u][0], f[u][0] + g[u][1]), f[u][1] + g[u][0]);
    ans = max(ans, res);
    int t0 = 0, t1 = -INF32, t2 = -INF32, v1 = 0, v2 = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y, t;
        t = v != fa ? max(f[v][0], f[v][1] + e[j].z) : max(g[u][0], g[u][1]);
        t0 += t;
        t = v != fa ? f[v][0] + e[j].z - t : g[u][0] + e[j].z - t;
        if (t1 < t) {
            t2 = t1, v2 = v1, t1 = t, v1 = v;
        } else if (t2 < t) {
            t2 = t, v2 = v;
        }
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            int t = max(f[v][0], f[v][1] + e[j].z);
            g[v][0] = t0 - t;
            g[v][1] = t0 - t + (v != v1 ? t1 : t2) + e[j].z;
            dp_outside(v, u);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        e[j].y = y;
        e[j].z = z;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].z = z;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dp_inside(1, 0);
    g[1][0] = -INF32;
    g[1][1] = 0;
    dp_outside(1, 0);
    printf("%d\n", ans);
    return 0;
}