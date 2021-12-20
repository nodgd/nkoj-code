#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_M = 300000 + 5;

int N, M;
i64 dis[MAX_N];
int p[MAX_N], d_i[MAX_N], d_o[MAX_N];
struct Edge {
    int x, y, z;
} e[MAX_M];

int main() {
    mt19937_64 Rand(time(0));
    N = 1000 + 1;
    M = 3000;
    
    i64 D = 1e7 * (N - 1);
    int G = N;
    for (int i = 2; i <= N; i ++) {
        dis[i] = Rand() % D + 1;
    }
    for (int i = 1; i <= N; i ++) {
        if (dis[1] > dis[i]) swap(dis[1], dis[i]);
        if (dis[N] < dis[i]) swap(dis[N], dis[i]);
        p[i] = i;
    }
    sort(p + 1, p + 1 + N, [] (int i, int j) {
        return dis[i] < dis[j];
    });
    for (int i = 2; i <= N; i ++) {
        assert(dis[p[i]] - dis[p[i - 1]] <= 1e9);
    }
    assert(p[1] == 1);
    assert(p[N] == N);
    for (int i = 1; i <= M; i ++) {
        if (i < N) {
            e[i].x = p[i];
            e[i].y = p[i + 1];
            e[i].z = dis[p[i + 1]] - dis[p[i]];
        } else {
            while (1) {
                int j = Rand() % N + 1;
                if (Rand() % 100 == 0) j = 1;
                if (Rand() % 100 == 0) j = N;
                int k = j - 100 + Rand() % 201;
                if (j == N) swap(j, k);
                if (k < 1 || k > N || j == N || k == 1) continue;
                if (j == 1 && d_o[j] == G) continue;
                if (k == N && d_i[k] == G) continue;
                i64 d = max(dis[p[k]] - dis[p[j]], 0ll);
                if (d > 1e9) continue;
                i64 t = 1e9 - d;
                e[i].x = p[j];
                e[i].y = p[k];
                e[i].z = d + Rand() % (t + 1);
                break;
            }
        }
        d_o[e[i].x] ++;
        d_i[e[i].y] ++;
    }
    fprintf(stderr, "deg[1]=%d,%d  deg[N]=%d,%d  dis[N]=%lld\n", d_i[1],d_o[1], d_i[N], d_o[N], dis[N]);

    freopen("3.in", "w", stdout);
    printf("%d %d\n", N - 1, M);
    for (int i = 1; i <= M; i ++) {
        if (e[i].y == N) e[i].y = 1;
        assert(1 <= e[i].x && e[i].x < N);
        assert(1 <= e[i].y && e[i].y < N);
        assert(0 <= e[i].z && e[i].z <= 1e9);
        printf("%d %d %d\n", e[i].x, e[i].y, e[i].z);
    }
    return 0;
}