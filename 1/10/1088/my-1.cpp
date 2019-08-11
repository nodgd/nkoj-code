#include <cstdio>
#include <cstdlib>
#include <queue>

using namespace std;

int main() {
    int N, K;
    scanf("%d%d", &N, &K);
    printf("%d", [&] () {
        queue<int> que;
        que.push(N);
        const int INF32 = 999999999;
        const int MAX_N = 200000 + 5;
        static int dis[MAX_N];
        for (int i = 0; i <= N || i < K * 2; i ++) {
            dis[i] = INF32;
        }
        dis[N] = 0;
        while (!que.empty()) {
            int p = que.front();
            que.pop();
            if (p >= K && dis[K] > dis[p] + p - K) {
                dis[K] = dis[p] + p - K;
            } else if (p < K) {
                auto move = [&] (int q) {
                    if (q >= 0 && dis[q] > dis[p] + 1) {
                        dis[q] = dis[p] + 1;
                        que.push(q);
                    }
                };
                move(p - 1);
                move(p + 1);
                move(p << 1);
            }
        }
        return dis[K];
    } ());
    return 0;
}