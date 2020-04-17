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

const int MAX_N = 1001 + 5;
const int MAX_V = 1001 * 1001 * 2 + 5;
const int MAX_E = 1001 * 1001 * 6 + 5;
const i64 INF64 = 999999999999999999ll;

int N, M;
int S, T, E;
struct Edge {
    int y, z, next;
} e0[MAX_E], e1[MAX_E];

struct Heap {
    int h[MAX_V], pos[MAX_V], n;
    i64* dis;
    void init(i64* dis_) {
        for (int i = 1; i <= n; i ++) {
            pos[h[i]] = 0;
        }
        n = 0;
        dis = dis_;
    }
    inline void shift_up(register int i) {
        register int j = i >> 1, t = h[i];
        while (j >= 1) {
            if (dis[t] < dis[h[j]]) {
                h[i] = h[j];
                pos[h[i]] = i;
                i = j;
                j = i >> 1;
            } else {
                break;
            }
        }
        h[i] = t;
        pos[t] = i;
    }
    inline void shift_down(register int i) {
        register int j = i << 1, t = h[i];
        while (j <= n) {
            if (j < n && dis[h[j]] > dis[h[j + 1]]) {
                j ++;
            }
            if (dis[t] > dis[h[j]]) {
                h[i] = h[j];
                pos[h[i]] = i;
                i = j;
                j = i << 1;
            } else {
                break;
            }
        }
        h[i] = t;
        pos[t] = i;
    }
    inline void insert_or_update(int v) {
        if (!pos[v]) {
            pos[v] = ++ n;
            h[n] = v;
        }
        shift_up(pos[v]);
    }
    inline int top_and_pop() {
        int v = h[1];
        h[1] = h[n --];
        pos[v] = 0;
        if (n) {
            pos[h[1]] = 1;
            shift_down(1);
        }
        return v;
    }
} heap;

struct Graph {
    int S, T, V, E, elast[MAX_V];
    i64 dis[MAX_V];
    Edge* e;
    void init(int S_, int T_, Edge* e_) {
        S = S_;
        T = T_;
        V = max(S, T);
        e = e_;
        E = 2;
    }
    inline void add_edge(int a, int b, int c0, int c1) {
        e[E].y = b;
        e[E].z = c0;
        e[E].next = elast[a];
        elast[a] = E ++;
        e[E].y = a;
        e[E].z = c1;
        e[E].next = elast[b];
        elast[b] = E ++;
    }
    void dijkstra() {
        for (int i = 1; i <= V; i ++) {
            dis[i] = INF64;
        }
        dis[S] = 0;
        heap.init(dis);
        heap.insert_or_update(S);
        while (heap.n) {
            int u = heap.top_and_pop();
            if (u == T) {
                break;
            }
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (dis[v] > dis[u] + e[j].z) {
                    dis[v] = dis[u] + e[j].z;
                    heap.insert_or_update(v);
                }
            }
        }
    }
} G0, G1, G;

int main() {
    N = read_int();
    M = read_int();
    #define id0(i,j) ((i) * (M + 1) + (j) + 1)
    G0.init(id0(0, 0), id0(N, M), e0);
    G1.init(id0(N, M), id0(0, 0), e0);
    for (int i = 0; i <= N; i ++) {
        for (int j = 0; j < M; j ++) {
            int t = read_int();
            G0.add_edge(id0(i, j), id0(i, j + 1), t, t);
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j <= M; j ++) {
            int t = read_int();
            G0.add_edge(id0(i, j), id0(i + 1, j), t, t);
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            int t = read_int();
            G0.add_edge(id0(i, j), id0(i + 1, j + 1), t, t);
        }
    }
    memcpy(G1.elast, G0.elast, sizeof(G1.elast));
    G0.dijkstra();
    G1.dijkstra();
    i64 d = G0.dis[G0.T];
    #define id(i,j,k) ((i) * M + (j) + 1 << 1 | k)
    G.init(1, id(N - 1, M - 1, 1) + 1, e1);
    int k = 2;
    for (int i = 0; i <= N; i ++) {
        for (int j = 0; j < M; j ++, k += 2) {
            int c = e0[k].z;
            G.add_edge(
                i == N ? G.S : id(i, j, 1),
                i == 0 ? G.T : id(i - 1, j, 0),
                G0.dis[id0(i, j)] + c + G1.dis[id0(i, j + 1)] == d ? c : 0,
                G0.dis[id0(i, j + 1)] + c + G1.dis[id0(i, j)] == d ? c : 0
            );
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j <= M; j ++, k += 2) {
            int c = e0[k].z;
            G.add_edge(
                j == 0 ? G.S : id(i, j - 1, 1),
                j == M ? G.T : id(i, j, 0),
                G0.dis[id0(i, j)] + c + G1.dis[id0(i + 1, j)] == d ? c : 0,
                G0.dis[id0(i + 1, j)] + c + G1.dis[id0(i, j)] == d ? c : 0
            );
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++, k += 2) {
            int c = e0[k].z;
            G.add_edge(
                id(i, j, 0),
                id(i, j, 1),
                G0.dis[id0(i, j)] + c + G1.dis[id0(i + 1, j + 1)] == d ? c : 0,
                G0.dis[id0(i + 1, j + 1)] + c + G1.dis[id0(i, j)] == d ? c : 0
            );
        }
    }
    G.dijkstra();
    printf("%lld\n", G.dis[G.T]);
    return 0;
}