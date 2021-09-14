#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 250000 + 5;

int P, N, M, T, W;
int fath[MAX_N], vis[MAX_N], p[MAX_N];

void init_limits() {
    N = P == 2 ? 99999 :
        P == 3 || P == 4 || P == 6 ? 1000 :
        P == 5 ? 250 :
        P == 7 || P == 8 ? 20000 :
        100000;
    M = P == 1 ? 200000 :
        P == 2 ? 99998 :
        P == 3 || P == 4 || P == 6 ? 2500 :
        P == 5 ? 600 :
        P == 7 || P == 8 ? 50000 :
        250000;
    T = 1e9;
    T = (rand() << 15 | rand()) % (T / 5) + T / 10;
    T = P == 1 ? 0:
        P == 3 ? 1000 :
        T;
    W = P == 4 || P == 7 ? 0 : 1;
}


int main() {
    srand(13579);
    for (int i = 1; i < 1e9; i += rand());

    for (P = 1; P <= 10; P ++) {
        init_limits();
        
        static char fn[100];
        sprintf(fn, "data/%d.in", P);
        FILE *fo = fopen(fn, "w");

        fprintf(fo, "%d %d %d %d\n", N, M, T, W);
        fflush(fo);
        for (int i = 1; i <= N; i ++) p[i] = i;
        for (int i = 1; i <= 3; i ++) random_shuffle(p + 1, p + 1 + N);
        vis[1] = 1;
        for (int i = 1, k = 1; i <= M; i ++) {
            int u, v;
            while (1) {
                if (P == 2 || k < N && rand() % 3) {
                    // fprintf(stderr, "u=k+1\n");
                    u = k + 1;
                    v = max(k - rand() % 10, 1);
                    break;
                } else {
                    // fprintf(stderr, "u=rand %d\n", u);
                    u = (rand() << 15 | rand()) % k + 1;
                    for (v = u; v > 1 && (!vis[v] && rand() % 4 || vis[v] && rand() % 100 == 0); v = fath[v]);
                    assert(v > 0);
                    if (u != v) break;
                }
            }
            assert(1 <= u && u <= k + 1);
            assert(1 <= v && v <= k);
            assert(u != v);
            if (u == k + 1) {
                fath[u] = v;
                k ++;
            } else {
                int t = 0;
                for (int x = u; x != v; x = fath[x]) t |= vis[x];
                if (!t) for (int x = u; x != v; x = fath[x]) vis[x] = 1;
            }
            if (rand() % 2) swap(u, v);
            fprintf(fo, "%d %d\n", p[u], p[v]);
            fflush(fo);
        }
        fclose(fo);
    }
    return 0;
}