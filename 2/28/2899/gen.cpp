#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int a[MAX_N], fath[MAX_N];
int son[MAX_N], bro[MAX_N], dfn[MAX_N][2], dfn_;

inline int rand_int() {
    int x = rand() << 15 ^ rand();
    return x << 1 | rand();
}

void dfs_init(int u) {
    dfn[u][0] = ++ dfn_;
    for (int v = son[u]; v; v = bro[v]) {
        dfs_init(v);
    }
    dfn[u][1] = dfn_ + 1;
}
void bit__init() {
    for (register int i = 1; i <= N; i ++) {
        c[dfn[i][0]] ^= a[i];
        c[dfn[i][1]] ^= a[i];
    }
    c[N + 1] = 0;
    for (register int i = 1; i <= N; i ++) {
        c[i] ^= c[i - 1];
    }
    for (register int i = N; i >= 1; i --) {
        c[i] ^= c[i & i - 1];
    }
}
void bit__modify(int pos, int val) {
    for (register int j = pos; j <= N; j += j & -j) {
        c[j] ^= val;
    }
}
int bit__query(int pos) {
    int res = 0;
    for (register int j = pos; j >= 1; j -= j & -j) {
        res ^= c[j];
    }
    return res;
}

int main() {
    srand(time(0));
    freopen("data/data1.in", "w", stdout);
    int N = 500000;
    int Q = 500000;
    int X = (1 << 13) - 1;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        a[i] = rand_int();
        if (i <= N * 0.25 || rand() % 100) {
            a[i] &= X;
        }
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    int Bs = max(sqrt(N * 0.5), 10.);
    for (int i = 2; i <= N; i ++) {
        if (i <= N * 0.5) {
            if (i % Bs == 1) {
                int j = i / Bs + 1 >> 1;
                fath[i] = (j - 1) * Bs + 1 + rand() % 10;
            } else {
                fath[i] = i - 1;
            }
        } else if (i <= N * 0.75) {
            fath[i] = i - 1 - rand() % 10;
        } else {
            fath[i] = rand_int() % (i - 1) + 1;
        }
        fath[i] = max(1, min(fath[i], i - 1));
        printf("%d %d\n", i, fath[i]);
    }

    for (int i = 2; i <= N; i ++) {
        bro[i] = son[fath[i]];
        son[fath[i]] = i;
    }
    dfs_init(1);
    bit__init();
    printf("%d\n", Q);
    for (int i = 1; i <= Q;) {
        int op = rand() % 3;
        if (op == 0 && i + 1 <= Q) {
            int u = rand_int() % N + 1;
            int v = rand_int() % N + 1;
            int res = 0;
            if (dfn[u][0] > dfn[v][0]) {
                swap(u, v);
            }
            res ^= bit__query(dfn[u][0]);
            res ^= bit__query(dfn[v][0]);
            if (dfn[u][1] > dfn[v][0]) {
                res ^= a[u];
            }
            if (rand() % 2) {
                swap(u, v);
            }
            for (int k = rand() % 500, w = max(u, v); k-- && fath[w]; w = fath[w]);
            printf("C %d %d\n", w, a[w] ^ res);
            bit__modify(dfn[w][0], res);
            bit__modify(dfn[w][1], res);
            a[w] ^= res;

            printf("Q %d %d\n", u, v);
        } else if (op == 1) {
            int u = rand_int() % N + 1;
            int v = rand_int() % N + 1;
            printf("Q %d %d\n", u, v);
        } else {
            int u = rand_int() % N + 1;
            int v = rand_int();
            printf("C %d %d\n", u, v);

            bit__modify(dfn[u][0], v ^ a[u]);
            bit__modify(dfn[u][1], v ^ a[u]);
            a[u] = v;
        }
    }

}