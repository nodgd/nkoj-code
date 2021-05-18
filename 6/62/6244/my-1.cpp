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
const int MAX_M = 400000 + 5;
const int P = 1000000007;
const i64 INF64 = 1e18;

int N, M, S, T;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_M];
int f[2][MAX_N], F;
int nh, h[MAX_N], ph[MAX_N];
i64 d[2][MAX_N], D;

void dijkstra(int s, int t, i64 dis[], int fp[]) {
    auto heap_shift_up = [&] (int i) {
        int j = i >> 1, t = h[i];
        while (j >= 1) {
            if (dis[h[j]] > dis[t]) {
                ph[h[i] = h[j]] = i;
                i = j, j = i >> 1;
            } else break;
        }
        ph[h[i] = t] = i;
    };
    auto heap_shift_down = [&] (int i) {
        int j = i << 1, t = h[i];
        while (j <= nh) {
            j += j < nh && dis[h[j]] > dis[h[j + 1]];
            if (dis[h[j]] < dis[t]) {
                ph[h[i] = h[j]] = i;
                i = j, j = i << 1;
            } else break;
        }
        ph[h[i] = t] = i;
    };
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF64, fp[i] = 0;
        h[i] = ph[i] = i;
    }
    nh = N, dis[s] = 0, fp[s] = 1;
    heap_shift_up(ph[s]);
    for (int i = 1, u; i <= N; i ++) {
        u = h[1], h[1] = h[nh --];
        ph[h[1]] = 1, ph[u] = 0;
        heap_shift_down(1);
        if (u == t) break;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y, z = e[j].z;
            if (dis[v] > dis[u] + z) {
                dis[v] = dis[u] + z, fp[v] = fp[u];
                heap_shift_up(ph[v]);
            } else if (dis[v] == dis[u] + z) {
                fp[v] += fp[u], fp[v] -= fp[v] >= P ? P : 0;
            }
        }
    }
}

int main() {
    N = read_int(), M = read_int(), S = read_int(), T = read_int();
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        e[j].y = y, e[j].z = z, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].z = z, e[j].next = elast[y], elast[y] = j ++;
    }
    dijkstra(S, T, d[0], f[0]), dijkstra(T, S, d[1], f[1]);
    D = d[0][T], F = 1ll * f[0][T] * f[1][S] % P;
    for (int i = 1; i <= N; i ++) {
        if (d[0][i] + d[1][i] == D && d[0][i] == d[1][i]) {
            int tf = 1ll * f[0][i] * f[1][i] % P;
            F = (F - 1ll * tf * tf) % P;
        }
    }
    for (int i = 2; i <= M << 1; i ++) {
        int u = e[i ^ 1].y, v = e[i].y, z = e[i].z;
        if (d[0][u] + d[1][v] + z == D && d[0][u] << 1 < D && d[1][v] << 1 < D) {
            int tf = 1ll * f[0][u] * f[1][v] % P;
            F = (F - 1ll * tf * tf) % P;
        }
    }
    F += F < 0 ? P : 0;
    printf("%d\n", F);
    return 0;
}