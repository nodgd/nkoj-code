#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_V = 200 + 15;
const int MAX_E = 30000 + 5;
const int INF32 = 999999999;

int N, M, K;
char m[MAX_N][MAX_N];
vector<pair<int, int>> a, b;
int S, T, E, Flow, Cost;
int elast[MAX_V], dis[MAX_V], pre[MAX_V];
bool inq[MAX_V];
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
        dis[i] = INF32;
    }
    dis[S] = 0;
    pre[S] = 0;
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
    if (dis[T] == INF32) {
        return false;
    }
    int f = INF32;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f;
    Cost += f * dis[T];
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return true;
}

int main() {
    while (true) {
        scanf("%d%d", &N, &M);
        if (N == 0 && M == 0) {
            break;
        }
        for (int i = 1; i <= N; i ++) {
            scanf("%s", m[i] + 1);
            for (int j = 1; j <= M; j ++) {
                if (m[i][j] == 'm') {
                    a.push_back(make_pair(i, j));
                } else if (m[i][j] == 'H') {
                    b.push_back(make_pair(i, j));
                }
            }
        }
        K = a.size();
        S = K + K + 1;
        T = S + 1;
        E = 2;
        for (int i = 0; i < K; i ++) {
            add_edge(S, i + 1, 1, 0);
            add_edge(i + 1 + K, T, 1, 0);
        }
        for (int i = 0; i < K; i ++) {
            for (int j = 0; j < K; j ++) {
                int d = abs(a[i].first - b[j].first) + abs(a[i].second - b[j].second);
                add_edge(i + 1, j + 1 + K, 1, d);
            }
        }
        Flow = Cost = 0;
        while (spfa());
        printf("%d\n", Cost);
        memset(elast + 1, 0, sizeof(int) * T);
        a.clear();
        b.clear();
    }
    return 0;
}