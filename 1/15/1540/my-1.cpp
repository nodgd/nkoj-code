#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_M = 10000 + 5;
const int MAX_K = 100 + 5;
const int INF32 = 1e9;

int N, M, K;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_M];
vector<int> dis[MAX_N];

int main() {
    scanf("%d%d%d", &N, &M, &K);
    for (int i = 1, x; i <= M; i ++) {
        scanf("%d%d%d", &x, &e[i].y, &e[i].z);
        e[i].next = elast[x];
        elast[x] = i;
    }
    dis[1].push_back(0);
    for (int u = 2; u <= N; u ++) {
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y, w = e[j].z;
            for (int d: dis[v]) {
                dis[u].push_back(d + w);
            }
        }
        sort(dis[u].begin(), dis[u].end());
        if (dis[u].size() > K) {
            dis[u].resize(K);
        }
    }
    dis[N].resize(K, -1);
    for (int i = 0; i < K; i ++) {
        printf("%d\n", dis[N][i]);
    }
    return 0;
}