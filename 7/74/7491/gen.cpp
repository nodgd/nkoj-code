#include <bits/stdc++.h>

using namespace std;

const int MAX_M = 500000 + 5;

int id[MAX_M], a[MAX_M];
int N, M, E, W, L, A;

struct Edge {
    int x, y, z;
} e[MAX_M];

void gen_kruscal_tree(int l, int r) {
    if (l == r) return;
    int mid = l + r <= N ? rand() % 10007 & 1 ? l : r - 1 : l + r >> 1;
    gen_kruscal_tree(l, mid);
    gen_kruscal_tree(mid + 1, r);
    int u = rand() % (mid - l + 1) + l;
    int v = rand() % (r - mid) + 1 + mid;
    int w = rand() % (W / 100 * 11 + 1);
    e[++ E] = (Edge) {id[u], id[v], w};
}

int main(int argc, char** argv) {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand() % 0xffff);
    assert(argc >= 2);
    int T = atoi(argv[1]);
    assert(1 <= T && T <= 20);
    static char buf[100];
    sprintf(buf, "commu/commu%d.in", T);
    freopen(buf, "w", stdout);
    N = T == 1 ? 50 :
        T == 2 ? 200 : 
        T <= 4 ? 1000 : 
        T <= 10 ? 50000 :
        200000;
    M = T == 1 ? 200 :
        T == 2 ? 1000 :
        T == 3 ? 2000 :
        T == 4 ? 5000 :
        T <= 10 ? 300000 :
        T <= 12 ? N - 1:
        500000;
    W = 1e8;
    L = 1e9;
    for (int i = 1; i <= 5; i ++) L -= rand() % L, L = max(L, 1000000);
    if (T == 5 || T == 13) L = 0;
    A = T == 6 || T == 14 ? 50 : 1e9;
    int w0 = rand() % (W + 1);

    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        id[i] = id[j], id[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int j = rand() % N + 1;
        swap(id[i], id[j]);
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = rand() % (A + 1);
    }
    gen_kruscal_tree(1, N);
    while (E < M) {
        int u, v, w;
        do {
            u = rand() % N + 1;
            v = rand() % N + 1;
        } while (u == v);
        w = rand() % (W / 10 * 9 + 1) + W / 10;
        e[++ E] = (Edge) {u, v, w};
    }
    for (int k = 1; k <= 5; k ++) {
        for (int i = 1; i <= M; i ++) {
            if (rand() % 10007 & 1) swap(e[i].x, e[i].y);
            swap(e[i], e[rand() % i + 1]);
        }
    }
    printf("%d %d %d\n", N, M, L);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        if (T == 7 || T == 15) e[i].z = w0;
        printf("%d %d %d\n", e[i].x, e[i].y, e[i].z);
    }
    while (clock() < 2e6);
    return 0;
}