#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_M = 20000 + 5;

int N, M, K;
int elast[MAX_N], ey[MAX_M], ez[MAX_M], enext[MAX_M];
int dis[MAX_N];

bool check(int z) {
    for (int i = 1; i <= N; i ++) {
        dis[i] = 1e9;
    }
    dis[1] = 0;
    deque<int> q;
    q.push_back(1);
    while (q.size()) {
        int u = q.front();
        q.pop_front();
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j], w = ez[j] > z;
            if (dis[v] > dis[u] + w) {
                dis[v] = dis[u] + w;
                if (w) {
                    q.push_back(v);
                } else {
                    q.push_front(v);
                }
            }
        }
    }
    return dis[N] <= K;
}

int main() {
    scanf("%d%d%d", &N, &M, &K);
    for (int i = 1, j = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        ey[j] = y, ez[j] = z, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, ez[j] = z, enext[j] = elast[y], elast[y] = j ++;
    }
    int l = 0, r = 1.1e6;
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%d\n", l <= 1e6 ? l : -1);
    return 0;
}