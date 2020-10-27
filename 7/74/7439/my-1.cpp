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

const int MAX_N = 300000 + 5;
const int MAX_M = 1800000 + 5;

int N, M, E;
int elast[MAX_N];
struct Edge {
    int y, next;
    f64 z;
} e[MAX_M];
f64 dis[MAX_N];
int hn, h[MAX_N], hp[MAX_N];

inline void add_edge(int x, int y, f64 z) {
    e[++ E].y = y;
    e[E].z = z;
    e[E].next = elast[x];
    elast[x] = E;
}
inline void heap_shift_up(int i) {
    int j = i >> 1, t = h[i];
    while (j >= 1) {
        if (dis[h[j]] > dis[t]) {
            hp[h[i] = h[j]] = i;
            i = j, j = i >> 1;
        } else {
            break;
        }
    }
    hp[h[i] = t] = i;
}
inline void heap_shift_down(int i) {
    int j = i << 1, t = h[i];
    while (j <= hn) {
        j += j < hn && dis[h[j]] > dis[h[j + 1]];
        if (dis[t] > dis[h[j]]) {
            hp[h[i] = h[j]] = i;
            i = j, j = i << 1;
        } else {
            break;
        }
    }
    hp[h[i] = t] = i;
}
int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        f64 z = read_int();
        add_edge(x, y + N, z);
        add_edge(y, x + N, z);
        z = 1.0 / (1.0 - z);
        add_edge(x + N, y + N + N, -z);
        add_edge(y + N, x + N + N, -z);
        z = 1.0 / (1.0 - z);
        add_edge(x + N + N, y, z);
        add_edge(y + N + N, x, z);
    }
    hn = N;
    for (int i = 1; i <= N * 3; i ++) {
        dis[i] = 1e100;
        h[i] = hp[i] = i;
    }
    dis[1] = 0;
    for (int i = 1, u; i <= N; i ++) {
        hp[u = h[1]] = 0;
        hp[h[1] = h[hn --]] = 1;
        heap_shift_down(1);
        if (u == N || u == N + N || u == N + N + N) {
            break;
        }
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                heap_shift_up(hp[v]);
            }
        }
    }
    f64 ans = min(dis[N], min(dis[N + N], dis[N + N + N]));
    printf(ans < 1e90 ? "%.3lf\n" : "ju lao orz\n", ans);
    return 0;
}