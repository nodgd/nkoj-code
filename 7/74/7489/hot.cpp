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

const int MAX_N = 500000 + 5;
const int MAX_E = 2000000 + 5;
const int INF32 = 1e9;

int N, M, S, T;
int E, elast[MAX_N];
struct Edge {
    int y, next, t;
    i64 w;
} e[MAX_E];
i64 dis[MAX_N];
int hn, h[MAX_N], ph[MAX_N];

inline void add_edge(int x, int y, int t, int w) {
    e[++ E].y = y;
    e[E].t = t;
    e[E].w = 1ll * t * w;
    e[E].next = elast[x];
    elast[x] = E;
}
inline void heap_shift_up(int i) {
    int j = i >> 1, t = h[i];
    while (j >= 1) {
        if (dis[t] < dis[h[j]]) {
            ph[h[i] = h[j]] = i;
            i = j, j = i >> 1;
        } else {
            break;
        }
    }
    ph[h[i] = t] = i;
}
inline void heap_shift_down(int i) {
    int j = i << 1, t = h[i];
    while (j <= hn) {
        j += j < hn && dis[h[j + 1]] < dis[h[j]];
        if (dis[h[j]] <  dis[t]) {
            ph[h[i] = h[j]] = i;
            i = j, j = i << 1;
        } else {
            break;
        }
    }
    ph[h[i] = t] = i;
}

int main() {
    freopen("hot.in", "r", stdin);
    freopen("hot.out", "w", stdout);
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int t = read_int();
        int w = read_int();
        add_edge(x, y, t, w);
        add_edge(y, x, t, w);
    }
    S = read_int();
    T = read_int();
    for (int i = 1; i <= N; i ++) {
        dis[i] = 1e9;
        h[i] = ph[i] = i;
    }
    hn = N;
    dis[S] = 0;
    heap_shift_up(ph[S]);
    for (int u; hn && (u = h[1]) != T; ) {
        h[1] = h[hn --];
        ph[h[1]] = 1;
        ph[u] = 0;
        heap_shift_down(1);
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y, t = max((int) dis[u], e[j].t);
            if (dis[v] > t) {
                dis[v] = t;
                heap_shift_up(ph[v]);
            }
        }
    }
    int ans_t = dis[T];
    for (int i = 1; i <= N; i ++) {
        dis[i] = 1e18;
        h[i] = ph[i] = i;
    }
    hn = N;
    dis[S] = 0;
    heap_shift_up(ph[S]);
    for (int u; hn && (u = h[1]) != T; ) {
        h[1] = h[hn --];
        ph[h[1]] = 1;
        ph[u] = 0;
        heap_shift_down(1);
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            i64 w = dis[u] + e[j].w;
            if (e[j].t <= ans_t && dis[v] > w) {
                dis[v] = w;
                heap_shift_up(ph[v]);
            }
        }
    }
    printf("%d %lld\n", ans_t, dis[T]);
    return 0;
}