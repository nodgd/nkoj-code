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

const int MAX_N = 200 + 5;
const int MAX_E = 160000 + 5;
const int INF32 = 999999999;

int N, M, K;
int S, T, E, Flow, Cost;
int elast[MAX_N], dis[MAX_N], lev[MAX_N], pre[MAX_N];
struct Edge {
    int y, cap, cost, next;
} e[MAX_E];

inline void add_edge(int a, int b, int cap, int cost) {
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

bool dijkstra() {
    for (int i = 1; i <= N; i ++) {
        lev[i] += dis[i];
        dis[i] = INF32;
    }
    dis[S] = 0;
    priority_queue<pair<int, int>> pq;
    pq.push(make_pair(-dis[S], S));
    while (pq.size()) {
        auto tmp = pq.top();
        pq.pop();
        int u = tmp.second;
        if (tmp.first != -dis[u]) {
            continue;
        }
        if (u == T) {
            break;
        }
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] + lev[v] > dis[u] + lev[u] + e[j].cost) {
                dis[v] = dis[u] + lev[u] + e[j].cost - lev[v];
                pre[v] = j;
                pq.push(make_pair(-dis[v], v));
            }
        }
    }
    if (dis[T] == INF32) {
        return false;
    }
    int f = K - Flow;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f;
    Cost += f * (dis[T] + lev[T]);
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
    S = 1;
    T = N;
    E = 2;
    for (int i = 1; i <= M; i ++) {
        int a = read_int();
        int b = read_int();
        int d = read_int();
        add_edge(a, b, 1, d);
        add_edge(b, a, 1, d);
    }
    while (dijkstra());
    printf("%d\n", Cost);
    return 0;
}