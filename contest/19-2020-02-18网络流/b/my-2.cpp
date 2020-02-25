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

const int MAX_N = 500 + 5;
const int MAX_E = 40000 + 5;
const int INF32 = 999999999;

int N, M, S, T, E;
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
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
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
    for (int i = 1; i <= T; i ++) {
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
            if (flow_now == flow || dis[S] == T) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = T;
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
    for (int i = 1; i <= M; i ++) {
        int a = read_int();
        int b = read_int();
        int c = read_int();
        add_edge(a, b, c);
    }
    int ans = 0;
    for (bfs(); dis[S] < T; ans += isap(S, INF32));
    printf("%d\n", ans);
    for (int i = 2; i < E; i += 2) {
        if (e[i].c) {
            e[i].c = INF32;
            e[i ^ 1].c = 0;
        } else {
            e[i].c = 1;
            e[i ^ 1].c = 0;
        }
    }
    ans = 0;
    for (bfs(); dis[S] < T; ans += isap(S, INF32));
    printf("%d\n", ans);
    return 0;
}