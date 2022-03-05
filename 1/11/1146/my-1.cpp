#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500 + 5;
const int MAX_M = 6000 + 5;

int T, N, M, W;
int E, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_M];
int dis[MAX_N], inq[MAX_N], cnt[MAX_N];
queue<int> q;

void add_edge(int x, int y, int z) {
    E ++, e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E;
}
bool spfa() {
    for (int i = 1; i <= N; i ++) {
        q.push(i), inq[i] = cnt[i] = 1;
    }
    while (!q.empty()) {
        int u = q.front();
        inq[u] = 0;
        q.pop();
        for (int j = elast[u], v; j; j = e[j].next) {
            if (dis[v = e[j].y] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                if (!inq[v]) {
                    q.push(v);
                    inq[v] = 1;
                    if (++ cnt[v] >= N) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d%d", &N, &M, &W);
        for (int i = 1; i <= M; i ++) {
            int x, y, z;
            scanf("%d%d%d", &x, &y, &z);
            add_edge(x, y, z);
            add_edge(y, x, z);
        }
        for (int i = 1; i <= W; i ++) {
            int x, y, z;
            scanf("%d%d%d", &x, &y, &z);
            add_edge(x, y, -z);
        }
        printf(spfa() ? "YES\n" : "NO\n");

        for (int i = 1; i <= N; i ++) {
            elast[i] = 0;
        }
        E = 0;
    }
    return 0;
}