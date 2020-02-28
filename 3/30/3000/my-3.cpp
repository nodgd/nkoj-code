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
int S, T, E, Flow;
long long Cost;
int elast[MAX_N], dis[MAX_N], pre[MAX_N];
bool inq[MAX_N];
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

bool spfa() {
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
    }
    queue<int> q;
    q.push(S);
    dis[S] = 0;
    inq[S] = true;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = false;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] > dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j; //pre[v]记录路径
                if (!inq[v]) {
                    inq[v] = true;
                    q.push(v);
                }
            }
        }
    }
    if (dis[T] == INF32) {  //找不到增广路
        return false;
    }
    int f = INF32;  //计算增广路的流量
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {  //沿着pre[v]的反边往回走
        f = min(f, e[pre[v]].cap);
    }
    f = min(f, K - Flow);   //这道题要求总流量=K，如果是普通费用流就不写这句
    Flow += f;
    Cost += f * dis[T];
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {  //再走一遍，改边的容量
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return Flow < K;   //这道题总流量==K就停，如果是普通费用流就return true
}

int main() {
    scanf("%d%d%d", &N, &M, &K);
    S = 1;
    T = N;
    E = 2;
    for (int i = 1; i <= M; i ++) {
        int a = read_int();
        int b = read_int();
        int c = read_int();
        add_edge(a, b, 1, c);   //无向图费用流的正反边各自都有后悔边
        add_edge(b, a, 1, c);
    }
    while (spfa());
    printf("%lld\n", Cost);
    return 0;
}