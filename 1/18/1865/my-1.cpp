#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_V = 200 + 5;
const int MAX_E = 100000 + 5;
const int INF32 = 999999999;

int N, M;
map<string, int> city;

int S, T, E, Flow, Cost;
int elast[MAX_V], dis[MAX_V], pre[MAX_V], inq[MAX_V];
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
    for (int i = 1; i <= T; i ++) {
        dis[i] = -INF32;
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
            if (e[j].cap && dis[v] < dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] = true;
                    q.push(v);
                }
            }
        }
    }
    if (dis[T] == -INF32) {
        return false;
    }
    int f = 2 - Flow;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f;
    Cost += f * dis[T];
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return Flow < 2;
}

int main() {
    scanf("%d%d", &N, &M);
    static char name[20];
    S = 2;
    T = N << 1 | 1;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        scanf("%s", name);
        city[name] = i;
        add_edge(i << 1, i << 1 | 1, i == 1 || i == N ? 2 : 1, 1);
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%s", name);
        int a = city[name];
        scanf("%s", name);
        int b = city[name];
        if (a > b) {
            swap(a, b);
        }
        if (a < b) {
            add_edge(a << 1 | 1, b << 1, 1, 0);
        }
    }
    while (spfa());
    printf("%d\n", Flow == 2 ? Cost - 2 : 1);
    return 0;
}