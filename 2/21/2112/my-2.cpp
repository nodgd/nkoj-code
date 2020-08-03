#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 200000 + 5;

int N, M, E;
int elast[MAX_N], dis[MAX_N], inq[MAX_N], cnt[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_M];

void add_edge(int x, int y, int z) {
    e[++ E].y = y;
    e[E].z = z;
    e[E].next = elast[x];
    elast[x] = E;
}

bool spfa() {
    deque<int> q;
    for (int i = 1; i <= N; i ++) {
        dis[i] = 1;
        inq[i] = 1;
        cnt[i] = 1;
        q.push_back(i);
    }
    while (!q.empty())  {
        int u = q.front();
        q.pop_front();
        inq[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] < dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                if (!inq[v]) {
                    if (++ cnt[v] >= N) {
                        return false;
                    }
                    inq[v] = 1;
                    if (e[j].z > 0) {
                        q.push_front(v);
                    } else {
                        q.push_back(v);
                    }
                }
            }
        }
    }
    return true;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int ty, a, b;
        scanf("%d%d%d", &ty, &a, &b);
        if (ty == 1) {
            add_edge(a, b, 0);
            add_edge(b, a, 0);
        } else if (ty == 2) {
            add_edge(a, b, 1);
        } else if (ty == 3) {
            add_edge(b, a, 0);
        } else if (ty == 4) {
            add_edge(b, a, 1);
        } else if (ty == 5) {
            add_edge(a, b, 0);
        }
    }
    if (spfa()) {
        long long ans = 0;
        for (int i = 1; i <= N; i ++) {
            ans += dis[i];
        }
        printf("%lld\n", ans);
    } else {
        printf("-1\n");
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}