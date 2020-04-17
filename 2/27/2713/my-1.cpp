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

const int MAX_N = 500 + 15;
const int MAX_E = 600000 + 5;
const int INF32 = 999999999;

int N, M, fio[MAX_N];
int S, T, V, E, Flow;
int elast[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N];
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
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    gap[0] = 0;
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
            int f = isap(v, min(flow - flow_now, e[j].c));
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
    E = 2;
    add_edge(N, 1, INF32);
    for (int i = 1; i <= M; i ++) {
        int a = read_int();
        int b = read_int();
        int cd = read_int();
        int cu = read_int();
        fio[a] -= cd;
        fio[b] += cd;
        if (cu -= cd) {
            add_edge(a, b, cu);
        }
    }
    S = N + 1, T = N + 2;
    int flow0 = 0;
    for (int i = 1; i <= N; i ++) {
        if (fio[i] > 0) {
            flow0 += fio[i];
            add_edge(S, i, fio[i]);
        } else if (fio[i] < 0) {
            add_edge(i, T, -fio[i]);
        }
    }
    for (V = T, bfs(); dis[S] < V; Flow += isap(S, INF32));
    assert(flow0 == Flow);
    for (int j = elast[S]; j; j = e[j].next) {
        e[j].c = e[j ^ 1].c = 0;
    }
    for (int j = elast[T]; j; j = e[j].next) {
        e[j].c = e[j ^ 1].c = 0;
    }
    S = N, T = 1;
    Flow = e[3].c;
    e[2].c = e[3].c = 0;
    for (V = N, bfs(); dis[S] < V; Flow -= isap(S, INF32));
    printf("%d\n", Flow);
    return 0;
}