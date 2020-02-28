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

const int MAX_N = 5000 + 15;
const int MAX_V = 10000 + 5;
const int MAX_E = 2100000 + 5;
const int INF32 = 999999999;

int N, M, S, T, V, E;
int id2[MAX_N];
int elast[MAX_V], ecur[MAX_V], dis[MAX_V];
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

bool bfs() {
    for (int i = 1; i <= V; i ++) {
        dis[i] = V;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    static int q[MAX_V], q_head, q_tail;
    q[0] = T;
    q_head = 0;
    q_tail = 1;
    while (q_head != q_tail) {
        int u = q[q_head ++];
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j ^ 1].c && dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                if (v == S) {
                    return true;
                }
                q[q_tail ++] = v;
            }
        }
    }
    return dis[S] < V;
}

int dfs(int u, int flow) {
    if (u == T) {
        return flow;
    }
    int flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[u] == dis[v] + 1) {
            int f = dfs(v, min(e[j].c, flow - flow_now));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow_now == flow) {
                break;
            }
        }
    }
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
        b = b ? b : INF32;
        add_edge(id2[u], v, b);
        add_edge(id2[v], u, b);
    }
    int ans = 0;
    for (; bfs(); ans += dfs(S, INF32));
    printf("%d\n", ans >> 1);
    fprintf(stderr, "V=%d, E=%d, clock=%d\n", V, E, clock());
    return 0;
}