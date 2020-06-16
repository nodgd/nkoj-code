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

const int MAX_N = 20000 + 5;
const int MAX_E = 400000 + 5;
const int INF32 = 1e9;
const int MAX_K = 20 + 5;
const int MAX_2K = 1 << 20 | 5;

int N, M, K, T;
int E, elast[MAX_N], dis[MAX_N];
int hn, h[MAX_N], ph[MAX_N];
struct Edge {
    int y, z, next;
    inline bool operator < (const Edge &b) const {
        return next < b.next || (next == b.next && z < b.z);
    }
} e[MAX_E];
void heap_shift_up(int i) {
    int j = i >> 1, t = h[i];
    while (j >= 1) {
        if (dis[t] < dis[h[j]]) {
            h[i] = h[j];
            ph[h[i]] = i;
            i = j;
            j = i >> 1;
        } else {
            break;
        }
    }
    h[i] = t;
    ph[t] = i;
}
void heap_shift_down(int i) {
    int j = i << 1, t = h[i];
    while (j <= hn) {
        if (j < hn && dis[h[j]] > dis[h[j + 1]]) {
            j ++;
        }
        if (dis[t] > dis[h[j]]) {
            h[i] = h[j];
            ph[h[i]] = i;
            i = j;
            j = i << 1;
        } else {
            break;
        }
    }
    h[i] = t;
    ph[t] = i;
}
void dijkstra(int st) {
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
        ph[i] = 0;
    }
    dis[st] = 0;
    h[hn = 1] = st;
    ph[st] = 1;
    int s = (1 << st) - 1;
    while (hn) {
        int u = h[1];
        register int ud = dis[u];
        h[1] = h[hn --];
        ph[u] = 0;
        ph[h[1]] = 1;
        heap_shift_down(1);
        if (u < st) s &= ~(1 << u);
        if (u == N) s &= ~1;
        if (s == 0) break;
        for (int j = elast[u]; j; j = e[j].next) {
            register int v = e[j].y, w = e[j].z;
            if (dis[v] > ud + w) {
                dis[v] = ud + w;
                if (!ph[v]) {
                    h[++ hn] = v;
                    ph[v] = hn;
                }
                heap_shift_up(ph[v]);
            }
        }
    }
}

int pv[MAX_K], d[MAX_K][MAX_K];
int f[MAX_2K][MAX_K];
int main() {
    N = read_int();
    M = read_int();
    K = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        e[++ E].next = x;
        e[E].y = y;
        e[E].z = z;
        e[++ E].next = y;
        e[E].y = x;
        e[E].z = z;
    }
    sort(e + 1, e + 1 + E);
    for (int i = 1; i <= E; i ++) {
        int x = e[i].next;
        e[i].next = elast[x];
        elast[x] = i;
    }
    if (K == 0) {
        dijkstra(1);
        printf("%d\n", dis[N]);
        return 0;
    }
    int md = 0;
    for (int i = 2; i <= K + 1; i ++) {
        dijkstra(i);
        for (int j = 1; j <= i - 1; j ++) {
            d[i][j] = d[j][i] = dis[j];
        }
        d[0][i] = d[i][0] = dis[N];
    }
    T = read_int();
    while (T --) {
        int x = read_int();
        int y = read_int();
        pv[y - 2] |= 1 << x - 2;
    }
    for (int s = 0; s < 1 << K; s ++) {
        for (int i = 0; i < K; i ++) {
            f[s][i] = INF32;
        }
    }
    for (int s = 1; s < 1 << K; s ++) {
        for (int i = 0; i < K; i ++) {
            if (s >> i & 1) {
                if (s == 1 << i && pv[i] == 0) {
                    f[s][i] = d[1][i + 2];
                }
                if (f[s][i] < INF32) {
                    for (int j = 0; j < K; j ++) {
                        if ((~s >> j & 1) && s - pv[j] == (s ^ pv[j])) {
                            f[s | 1 << j][j] = min(f[s | 1 << j][j], f[s][i] + d[i + 2][j + 2]);
                        }
                    }
                }
            }
        }
    }
    int ans = INF32, s = (1 << K) - 1;
    for (int i = 0; i < K; i ++) {
        ans = min(ans, f[s][i] + d[i + 2][0]);
    }
    printf("%d\n", ans);
    return 0;
}