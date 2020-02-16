#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_M = 10000 + 5;

int N, M, S, T;
struct Edge {
    int y, c, next;
} e[MAX_M];
int elast[MAX_N], pre[MAX_N];
long long flow;

void add_edge(int j, int u, int v, int c) {
    e[j].y = v;
    e[j].c = c;
    e[j].next = elast[u];
    elast[u] = j;
}

bool bfs() {
    for (int i = 1; i <= N; i ++) {
        pre[i] = 0;
    }
    queue<int> q;
    q.push(S);
    bool stop = false;
    while (q.size() && !stop) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].c > 0 && !pre[v] && v != S) {
                pre[v] = j;
                if (v == T) {
                    stop = true;
                    break;
                }
                q.push(v);
            }
        }
    }
    if (!stop) {
        return false;
    }
    int f = 0x7fffffff;
    for (int v = T, u; pre[v]; v = u) {
        int j = pre[v];
        u = e[j ^ 1].y;
        f = min(f, e[j].c);
    }
    flow += f;
    for (int v = T, u; pre[v]; v = u) {
        int j = pre[v];
        e[j].c -= f;
        e[j ^ 1].c += f;
        u = e[j ^ 1].y;
    }
    return true;
}

int main() {
    scanf("%d%d", &N, &M);
    scanf("%d%d", &S, &T);
    for (int i = 1, j = 2; i <= M; i ++) {
        int u, v, c;
        scanf("%d%d%d", &u, &v, &c);
        add_edge(j ++, u, v, c);
        add_edge(j ++, v, u, 0);
    }
    while (bfs());
    printf("%lld\n", flow);
    return 0;
}