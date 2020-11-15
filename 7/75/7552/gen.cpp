#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, M;
int E, ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int c[MAX_N], cnt[MAX_N], id[MAX_N << 1], dfn_;

void add_edge(int x, int y) {
    ey[++ E] = y;
    enext[E] = elast[x];
    elast[x] = E;
    ey[++ E] = x;
    enext[E] = elast[y];
    elast[y] = E;
}
void dfs(int u, int fa) {
    id[++ dfn_] = u;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs(v, u);
        }
    }
}

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    N = 10;
    M = 3;
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (1 || i > N * 0.50) j = i - 1 - rand() % 10;
        if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
        j = max(1, j);
        add_edge(j, i);
    }
    int Rt = (rand() << 15 | rand()) % N + 1;
    Rt = 1;
    dfs(Rt, 0);
    if (1) {
        for (int i = 1; i <= N; i ++) id[i + N] = id[i];
        int delta = (rand() << 15 | rand()) % N + 1;
        for (int i = 1; i <= N; i ++) id[i] = id[i + delta];
    }
    if (1) {
        int m = 0, j = 1;
        for (int i = 1; i <= N; i ++) {
            if (m < M) {
                int t;
                do {
                    t = (rand() << 15 | rand()) % M + 1;
                } while (cnt[t]);
                c[id[i]] = t;
                cnt[t] ++;
                m += cnt[t] == 1;
            } else {
                int t = c[id[j]];
                c[id[i]] = t;
                cnt[t] ++;
            }
            for (; j <= i && cnt[c[id[j]]] > 1; j ++) {
                cnt[c[id[j]]] --;
            }
        }
    }
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", c[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i < N; i ++) {
        printf("%d %d\n", ey[i * 2], ey[i * 2 - 1]);
    }
    return 0;
}