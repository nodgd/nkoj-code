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

typedef long long i64;

const int MAX_N = 300 + 5;
const int MAX_V = 600 + 15;
const int MAX_E = 200000 + 5;
const int INF32 = 1000000000;
const i64 INF64 = 1000000000000000000ll;

int N, M, K;
int d[MAX_N][MAX_N];
int S, T, E, Flow;
i64 Cost, dis[MAX_V];
int elast[MAX_V], pre[MAX_V], inq[MAX_V];
struct Edge {
    int y, cap, next;
    i64 cost;
} e[MAX_E];

inline void add_edge(int a, int b, int cap, i64 cost) {
    e[E].y = b;
    e[E].cap = cap;
    e[E].cost = cost;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].cap = 0;
    e[E].cost = -cost;
    e[E].next = elast[b];
    elast[b] = E ++;
}

bool spfa() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = INF64;
    }
    dis[S] = 0;
    queue<int> q;
    q.push(S);
    inq[S] = true;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = false;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] > dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] = true;
                    q.push(v);
                }
            }
        }
    }
    if (dis[T] >= 0) {
        return false;
    }
    int f = K - Flow;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f;
    Cost += f * dis[T];
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return Flow < K;
}

int main() {
    N = read_int();
    M = read_int();
    K = read_int();
    for (int i = 0; i <= N; i ++) {
        for (int j = 0; j <= N; j ++) {
            d[i][j] = INF32;
        }
        d[i][i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        int a = read_int();
        int b = read_int();
        int c = read_int();
        if (d[a][b] > c) {
            d[a][b] = c;
            d[b][a] = c;
        }
    }
    for (int k = 0; k <= N; k ++) {
        for (int i = 0; i <= N; i ++) {
            for (int j = 0; j <= N; j ++) {
                d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
            }
        }
    }
    S = 1;
    T = N * 2 + 2;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        add_edge(S, i << 1, 1, d[0][i]);
        add_edge(i << 1, i << 1 | 1, 1, -INF32);
        add_edge(i << 1 | 1, T, 1, d[0][i]);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            add_edge(i << 1 | 1, j << 1, 1, d[i][j]);
        }
    }
    while (spfa());
    printf("%lld\n", Cost + 1ll * N * INF32);
    return 0;
}