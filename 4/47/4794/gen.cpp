#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 200000 + 5;

int N, M;
struct Edge {
    int x, y;
} e[MAX_M];

//链 或 环
void gen1(int n, int ty) {
    printf("gen1: n=%d, ty=%d\n", n, ty);
    N = n, M = N - 1;
    for (int i = 1; i < N; i ++) {
        e[i] = (Edge) {i, i + 1};
    }
    if (ty) e[++ M] = (Edge) {1, N};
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

//普通树 或者 基环树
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
    printf("gen4: N=%d, k=%d\n", N, k);
    static int v[MAX_N];
    v[0] = v[k] = 1;
    for (int i = 2; i <= N; i += k - 1) {
        for (int j = 1; j < k; j ++) v[j] = i + j - 1;
        for (int j = 0; j < k; j ++) e[++ M] = (Edge) {v[j], v[j + 1]};
    }
}

//链状k元环
void gen5(int n, int k) {
    int n_ = (n - 1) / (k - 1);
    N = n_ * (k - 1) + 1;
    printf("gen5: N=%d, k=%d\n", N, k);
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

void write(int p, int q, int W = 1000000) {
    static char fn[100];
    // sprintf(fn, "data/data%d-%d.in", p, q);
    sprintf(fn, "datax.in");
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    
    static int a[MAX_N];
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j], a[j] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(e[i], e[j]);
    }
    for (int i = 1; i <= M; i ++) {
        if (rand() % 2) swap(e[i].x, e[i].y);
        int w = (rand() << 15 | rand()) % W + 1;
        fprintf(f, "2 %d %d\n", a[e[i].x], a[e[i].y]);
    }
    fclose(f);
}

void gen_all() {
    //子任务1 链
    int p = 1, q = 0;
    gen1(10, 0), write(p, ++ q);
    gen1(1000, 0), write(p, ++ q);
    gen1(100000, 0), write(p, ++ q);

    //子任务2 树
    p = 2, q = 0;
    gen3(10, 0), write(p, ++ q);//树
    gen3(1000, 0), write(p, ++ q);//树
    gen3(100000, 0), write(p, ++ q);//树

    //子任务3 环
    p = 3, q = 0;
    gen1(10, 1), write(p, ++ q);//环
    gen1(1000, 1), write(p, ++ q);//环
    gen1(100000, 1), write(p, ++ q);//环

    //子任务4 基环树
    p = 4, q = 0;
    gen3(10, 1), write(p, ++ q);//基环树
    gen3(1000, 1), write(p, ++ q);//基环树
    gen3(100000, 1), write(p, ++ q);//基环树

    //子任务5 n<=1000
    p = 5, q = 0;
    gen2(1000, 1000), write(p, ++ q);//普通仙人掌
    gen2(1000, 1000), write(p, ++ q);//普通仙人掌
    gen1(1000, 0), write(p, ++ q);//链
    gen1(1000, 1), write(p, ++ q);//环
    gen3(1000, 0), write(p, ++ q);//树
    gen3(1000, 1), write(p, ++ q);//基环树
    gen4(1000, 3), write(p, ++ q);//共点K元环
    gen4(1000, 5), write(p, ++ q);//共点K元环
    gen4(1000, 10), write(p, ++ q);//共点K元环
    gen4(1000, 76), write(p, ++ q);//共点K元环
    gen5(1000, 3), write(p, ++ q);//链状K元环
    gen5(1000, 5), write(p, ++ q);//链状K元环
    gen5(1000, 10), write(p, ++ q);//链状K元环
    gen5(1000, 76), write(p, ++ q);//链状K元环

    //子任务6 边权=1
    p = 6, q = 0;
    gen2(100000, 100000), write(p, ++ q, 1);//普通仙人掌
    gen2(100000, 100000), write(p, ++ q, 1);//普通仙人掌
    gen1(100000, 0), write(p, ++ q, 1);//链
    gen1(100000, 1), write(p, ++ q, 1);//环
    gen3(100000, 0), write(p, ++ q, 1);//树
    gen3(100000, 1), write(p, ++ q, 1);//基环树
    gen4(100000, 3), write(p, ++ q, 1);//共点K元环
    gen4(100000, 76), write(p, ++ q, 1);//共点K元环
    gen4(100000, 998), write(p, ++ q, 1);//共点K元环
    gen5(100000, 3), write(p, ++ q, 1);//链状K元环
    gen5(100000, 76), write(p, ++ q, 1);//链状K元环
    gen5(100000, 998), write(p, ++ q, 1);//链状K元环

    //子任务7 n<=10^5
    p = 7, q = 0;
    gen2(100000, 100000), write(p, ++ q);//普通仙人掌
    gen2(100000, 100000), write(p, ++ q);//普通仙人掌
    gen1(100000, 0), write(p, ++ q);//链
    gen1(100000, 1), write(p, ++ q);//环
    gen3(100000, 0), write(p, ++ q);//树
    gen3(100000, 1), write(p, ++ q);//基环树
    gen4(100000, 3), write(p, ++ q);//共点K元环
    gen4(100000, 76), write(p, ++ q);//共点K元环
    gen4(100000, 998), write(p, ++ q);//共点K元环
    gen5(100000, 3), write(p, ++ q);//链状K元环
    gen5(100000, 76), write(p, ++ q);//链状K元环
    gen5(100000, 998), write(p, ++ q);//链状K元环
}

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        for (int i = 1; i <= 1e9; i += rand());
    }
    
    gen2(19, 3), write(0, 0);
    fprintf(stderr, "gen_clock=%d\n", clock());
    return 0;
}