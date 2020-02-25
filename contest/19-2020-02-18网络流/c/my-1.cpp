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

const int MAX_N = 1000000 + 5;
const int MAX_V = 10000000 + 5;
const int MAX_E = 10000000 + 5;
const int INF32 = 999999999;

int N, M, S, T, V, E;
int id2[MAX_N];
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int a, int b, int c) {
    e[E].y = b;
    e[E].c = c;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = 0;
    e[E].next = elast[b];
    elast[b] = E ++;
}

void bfs() {
    for (int i = 1; i <= V; i ++) {
        dis[i] = V;
        ecur[i] = elast[i];
        gap[i] = 0;
    }
    gap[0] = 0;
    dis[T] = 0;
    queue<int> q;
    q.push(T);
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= V; i ++) {
        gap[dis[i]] ++;
    }
}

int isap(int u, int flow) {
    if (u == T) {
        return flow;
    }
    int flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[u] == dis[v] + 1) {
            int f = isap(v, min(e[j].c, flow - flow_now));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow_now == flow || dis[S] == V) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = V;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}


int main() {
    N = read_int();
    M = read_int();
    S = 1;
    T = N;
    E = 2;
    V = N;
    for (int i = 1; i <= N; i ++) {
        int a = read_int();
        if (a) {
            id2[i] = ++ V;
            add_edge(i, id2[i], a);
        } else {
            id2[i] = i;
        }
    }
    for (int i = 1; i <= M; i ++) {
        int u = read_int();
        int v = read_int();
        int b = read_int();
        if (b) {
            int x = ++ V;
            int y = ++ V;
            add_edge(id2[u], x, b);
            add_edge(id2[v], x, b);
            add_edge(x, y, b);
            add_edge(y, u, b);
            add_edge(y, v, b);
        } else {
            add_edge(id2[u], v, INF32);
            add_edge(id2[v], u, INF32);
        }
    }
    int ans = 0;
    for (bfs(); dis[S] < V; ans += isap(S, INF32));
    printf("%d\n", ans >> 1);
    //printf("%d\n", ans);
    fprintf(stderr, "V=%d, E=%d, clock=%d\n", V, E, clock());
    return 0;
}