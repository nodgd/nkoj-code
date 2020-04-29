#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, M, Q, Bs, Bn;

int E, fath[MAX_N], vr[MAX_N], er[MAX_N << 1], zr[MAX_N], Z;
struct Edge {
    int x, y, z, flag;
    bool operator < (const Edge &e) const {
        return flag > e.flag || flag == e.flag && y < e.y || flag == e.flag && y == e.y && x < e.x;
    }
} e[MAX_N << 1];
set<int> es[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

void rebuild_tree() {
    for (int i = 1; i <= E; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        er[i] = er[j];
        er[j] = i;
        e[i].flag = 0;
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    int cnt = 0;
    for (int i = 1; i <= E; i ++) {
        int x = get_fath(e[er[i]].x);
        int y = get_fath(e[er[i]].y);
        if (x != y) {
            e[er[i]].flag = 1;
            fath[x] = y;
            if (++ cnt == N - 1) {
                break;
            }
        }
    }
    if (cnt != N - 1) {
        fprintf(stderr, "cnt=%d\n", cnt);
        exit(0);
    }
    sort(e + 1, e + 1 + E);
}

void init_graph() {
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        // j = i;
        vr[i] = vr[j];
        vr[j] = i;
    }
    for (int i = 1; i < N; i ++) {
        int b = i / Bs;
        int l = b * Bs + 1;
        int j;
        int z = (rand() << 15 | rand());
        if (i + 1 == l) {
            j = (rand() << 15 | rand()) % i + 1;
        } else {
            j = max(l, i - rand() % 10);
            z &= ~zr[b];
        }
        int x = vr[i + 1];
        int y = vr[j];
        swap(x, x > y ? y : x);
        e[i].x = x;
        e[i].y = y;
        e[i].z = z;
        es[x].insert(y);
    }
    for (int i = N; i <= M; i ++) {
        int x, y;
        int b = (rand() << 15 | rand()) % Bn;
        int l = b * Bs + 1;
        int r = min((b + 1) * Bs, N);
        do {
            x = vr[(rand() << 15 | rand()) % (r - l + 1) + l];
            y = vr[(rand() << 15 | rand()) % (r - l + 1) + l];
            swap(x, x > y ? y : x);
        } while (x == y || es[x].count(y));
        e[i].x = x;
        e[i].y = y;
        e[i].z = (rand() << 15 | rand()) & ~zr[b];
        es[x].insert(y);
    }
    E = M;
    // rebuild_tree();
}

int main() {
    {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
        for (int i = 0; i < 1e9; i += rand());
    }
    freopen("data/data8.in", "w", stdout);
    N = 150000;
    M = 200000;
    Q = 200000;
    Bs = 1000;
    Bn = (N - 1) / Bs + 1;
    for (int j = 0; j < 6; j ++) {
        Z |= 1 << rand() % 30;
    }
    for (int i = 0; i < Bn; i ++) {
        zr[i] = Z;
        for (int j = 1; j <= 15; j ++) {
            int k;
            do {
                k = rand() % 30;
            } while (zr[i] >> k & 1);
            zr[i] |= 1 << k;
        }
    }
    printf("%d %d\n", N, M);
    init_graph();
    for (int i = 1; i <= M; i ++) {
        printf("%d %d %d\n", e[i].x, e[i].y, e[i].z);
    }
    printf("%d\n", Q);
    for (int i = 1, i0 = max(Q / 1000, 1); i <= Q; i ++) {
        int op = rand() % 3 + 1, x, y;
        op -= E <= N - 1 && op == 2;
        // op += E >= N + 40 && op == 1;
        if (op == 1) {
            int b = (rand() << 15 | rand()) % Bn;
            int l = b * Bs + 1;
            int r = min(N, (b + 1) * Bs);
            do {
                x = vr[(rand() << 15 | rand()) % (r - l + 1) + l];
                y = vr[(rand() << 15 | rand()) % (r - l + 1) + l];
                swap(x, x > y ? y : x);
            } while (x == y || es[x].count(y));
            es[x].insert(y);
            E ++;
            e[E].x = x;
            e[E].y = y;
            e[E].z = (rand() << 15 | rand()) & ~zr[b];
            printf("%d %d %d %d\n", op, e[E].x, e[E].y, e[E].z);
        } else if (op == 2) {
            int j = (rand() << 15 | rand()) % (E - N + 1) + N;
            printf("%d %d %d\n", op, e[j].x, e[j].y);
            es[e[j].x].erase(e[j].y);
            e[j] = e[E --];
        } else {
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % N + 1;
                swap(x, x > y ? y : x);
            } while (x == y);
            printf("%d %d %d\n", op, x, y);
        }
        if (i % i0 == 0) {
            fprintf(stderr, "i=%d, rebuild_tree()\n", i);
            rebuild_tree();
        }
    }
    return 0;
}