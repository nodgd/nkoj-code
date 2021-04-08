#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;
const int MAX_M = 100000 + 5;

int N, M;
struct Edge {
    int x, y;
} e[MAX_M];

//连通块至多4个点
void gen1() {
    printf("gen1:\n");
    N = 0, M = 0;
    for (int s = 0; s < 1 << 6; s ++) {
        if (__builtin_popcount(s) > 4) continue;
        int R = 1 + (rand() % 4 == 1);
        for (int r = 0; r <= R; r ++) {
            int v[4] = {N + 1, N + 2, N + 3, N + 4};
            N += 4;
            for (int i = 0; i < 6; i ++) {
                if (~s >> i & 1) continue;
                Edge t;
                if (i == 0) t.x = v[0], t.y = v[1];
                if (i == 1) t.x = v[0], t.y = v[2];
                if (i == 2) t.x = v[0], t.y = v[3];
                if (i == 3) t.x = v[1], t.y = v[2];
                if (i == 4) t.x = v[1], t.y = v[3];
                if (i == 5) t.x = v[2], t.y = v[3];
                e[++ M] = t;
            }
        }
    }
    assert(N <= 500);
}

//普通仙人掌，度数限制d
void gen2(int n, int d) {
    printf("gen2: n=%d, d=%d\n", n, d);
    static int fath[MAX_N], vis[MAX_N], deg[MAX_N];
    for (int i = 1; i <= N; i ++) {
        vis[i] = 0;
        deg[i] = 0;
    }
    N = n;
    for (int i = 1; i <= N * 1.2; i ++) {
        int x, y;
        if (i < N) {
            y = i + 1;
            if (i < N * 0.25) x = y >> 1;
            else if (i < N * 0.50) x = y - 1;
            else x = y - N * 0.25;
            fath[y] = x;
        } else if (i == N) {
            x = 1, y = N;
            for (int t = y; t != x; t = fath[t]) vis[t] = y;
        } else {
            int w = 1;
            for (; w <= 1000; w ++) {
                y = (rand() << 15 | rand()) % N + 1;
                if (!fath[fath[y]] || vis[y] || vis[fath[y]]) continue;
                if (deg[y] == d) continue;
                vector<int> xx;
                for (x = fath[fath[y]]; x; x = fath[x]) {
                    if (deg[x] < d) xx.push_back(x);
                    if (vis[x]) break;
                }
                if (xx.size() == 0) continue;
                x = (rand() << 15 | rand()) % (int)xx.size();
                x = xx[x];
                for (int s = y; s != x; s = fath[s]) vis[s] = y;
                break;
            }
            if (w > 1000) break;
        }
        deg[x] ++, deg[y] ++;
        assert(deg[x] <= d && deg[y] <= d);
        e[M = i] = (Edge) {x, y};
    }
}

//普通树或者基环树
void gen3(int n, int ty) {
    N = n;
    M = N - 1 + ty;
    for (int i = 2, j; i <= N; i ++) {
        if (i <= N * 0.25) j = i >> 1;
        else if (i <= N * 0.50) j = i - 1;
        else if (i <= N * 0.75) j = 1;
        else j = (rand() << 15 | rand()) % (i - 1) + 1;
        e[i - 1] = (Edge) {i, j};
    }
    if (ty) e[N] = (Edge) {1, N};
}

//共点k元环
void gen4(int n, int k) {
    int n_ = (n - 1) / (k - 1);
    N = n_ * (k - 1) + 1;
    M = 0;
    static int v[MAX_N];
    v[0] = v[k] = 1;
    for (int i = 2; i <= N; i += k - 1) {
        for (int j = 1; j < k; j ++) v[j] = i + j - 1;
        for (int j = 0; j < k; j ++) e[++ M] = (Edge) {v[j], v[j + 1]};
    }
}

//链状k元环
void gen5(int n, int k) {
    printf("gen5: n=%d, k=%d\n", n, k);
    int n_ = (n - 1) / (k - 1);
    N = n_ * (k - 1) + 1;
    M = 0;
    static int v[MAX_N];
    v[0] = 1;
    for (int i = 2; i <= N; i += k - 1) {
        v[k] = v[0];
        for (int j = 1; j < k; j ++) v[j] = i + j - 1;
        for (int j = 0; j < k; j ++) e[++ M] = (Edge) {v[j], v[j + 1]};
        int j = rand() % (k - 1) + 1;
        v[0] = v[j];
    }
}

void write(int p, int q) {
    static char fn[100];
    sprintf(fn, "data/data%d-%02d.in", p, q);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    
    static int a[MAX_N];
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        // j = i;
        a[i] = a[j], a[j] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(e[i], e[j]);
    }
    for (int i = 1; i <= M; i ++) {
        if (rand() % 2) swap(e[i].x, e[i].y);
        fprintf(f, "%d %d\n", a[e[i].x], a[e[i].y]);
    }
    fclose(f);
}

void gen_all() {
    //子任务1 连通块大小<=4 (顺便n<=500)
    int p = 1, q = 0;
    gen1(), write(p, ++ q);

    //子任务2 度数<=4 (依赖 子任务1)
    p = 2, q = 0;
    gen2(50000, 4), write(p, ++ q);//普通仙人掌 度数<=4
    gen2(50000, 4), write(p, ++ q);//普通仙人掌 度数<=4
    gen5(50000, 3), write(p, ++ q);//链状K元环
    gen5(50000, 4), write(p, ++ q);//链状K元环
    gen5(50000, 5), write(p, ++ q);//链状K元环
    gen5(50000, 10), write(p, ++ q);//链状K元环
    gen5(50000, 9876), write(p, ++ q);//链状K元环

    //子任务3 树
    p = 3, q = 0;
    gen3(50000, 0), write(p, ++ q);//树
    gen3(50000, 0), write(p, ++ q);//树
    gen3(50000, 0), write(p, ++ q);//树
    gen3(50000, 0), write(p, ++ q);//树

    //子任务4 基环树
    p = 4, q = 0;
    gen3(50000, 1), write(p, ++ q);//基环树
    gen3(50000, 1), write(p, ++ q);//基环树
    gen3(50000, 1), write(p, ++ q);//基环树
    gen3(50000, 1), write(p, ++ q);//基环树

    //子任务5 n<=500 (依赖 子任务1)
    p = 5, q = 0;
    gen2(500, 500), write(p, ++ q);//普通仙人掌
    gen2(500, 500), write(p, ++ q);//普通仙人掌
    gen4(500, 3), write(p, ++ q);//共点K元环
    gen4(500, 4), write(p, ++ q);//共点K元环
    gen4(500, 5), write(p, ++ q);//共点K元环
    gen4(500, 10), write(p, ++ q);//共点K元环
    gen4(500, 76), write(p, ++ q);//共点K元环
    gen5(500, 3), write(p, ++ q);//链状K元环
    gen5(500, 4), write(p, ++ q);//链状K元环
    gen5(500, 5), write(p, ++ q);//链状K元环
    gen5(500, 10), write(p, ++ q);//链状K元环
    gen5(500, 76), write(p, ++ q);//链状K元环
    gen3(500, 0), write(p, ++ q);//树
    gen3(500, 0), write(p, ++ q);//树
    gen3(500, 1), write(p, ++ q);//基环树
    gen3(500, 1), write(p, ++ q);//基环树

    //子任务6 n<=500 (依赖 子任务1~5)
    p = 6, q = 0;
    gen2(50000, 50000), write(p, ++ q);//普通仙人掌
    gen2(50000, 50000), write(p, ++ q);//普通仙人掌
    gen2(50000, 50000), write(p, ++ q);//普通仙人掌
    gen2(50000, 50000), write(p, ++ q);//普通仙人掌
    gen4(50000, 3), write(p, ++ q);//共点K元环
    gen4(50000, 4), write(p, ++ q);//共点K元环
    gen4(50000, 5), write(p, ++ q);//共点K元环
    gen4(50000, 10), write(p, ++ q);//共点K元环
    gen4(50000, 9876), write(p, ++ q);//共点K元环
    gen5(50000, 3), write(p, ++ q);//链状K元环
    gen5(50000, 4), write(p, ++ q);//链状K元环
    gen5(50000, 5), write(p, ++ q);//链状K元环
    gen5(50000, 10), write(p, ++ q);//链状K元环
    gen5(50000, 9876), write(p, ++ q);//链状K元环
    gen3(50000, 0), write(p, ++ q);//树
    gen3(50000, 0), write(p, ++ q);//树
    gen3(50000, 1), write(p, ++ q);//基环树
    gen3(50000, 1), write(p, ++ q);//基环树
}

int main() {
    srand(12345);
    for (int i = 1; i <= 1e9; i += rand());
    
    gen_all();
    fprintf(stderr, "gen_clock=%d\n", clock());
    return 0;
}