#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, M;
int fath[MAX_N], vis[MAX_N];
set<int> es[MAX_N];
pair<int,int> e[MAX_N];

int main(int argc, char* argv[]) {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int T = atoi(argv[1]);
    assert(1 <= T && T <= 10);
    char fn[100];
    sprintf(fn, "data/data%d.in", T);
    FILE *f = fopen(fn, "w");
    N = T <= 3 ? 6 + T :
        T <= 7 ? 2000 - rand() % 500 :
        1000000 - (rand() << 15 | rand()) % 500000;
    M = T <= 3 ? 9 + T * 2 :
        T <= 7 ? 2000 :
        1000000;
    M = min(N * (N - 1ll) / 2, 1ll * max(N - 1, M));
    for (int i = 1; i <= M; i ++) {
        int u, v;
        do {
            if (i < N) {
                u = i + 1;
                v = i < N * 0.3 ? i :
                    i <= N * 0.7 ? i - 1 - rand() % 5 :
                    i & 1 ? (rand() << 15 | rand()) % (int)(N * 0.4) + N * 0.3 :
                    fath[u - 1];
                v = max(v, 1);
                v = min(v, u - 1);
                fath[u] = v;
            } else if (clock() < 2000) {
                do {
                    u = (rand() << 15 | rand()) % N + 1;
                } while (vis[u] && clock() < 2000);
                int d = rand() % min(N - 1, 20) + 1;
                d = 2;
                for (v = u; d && fath[v] && !vis[v]; v = fath[v]);
                if (i == N) u = N, v = rand() % (N / 3) + 1;
            } else if (clock() < 4000) {
                u = (rand() << 15 | rand()) % (int) (N * 0.7) + 1 | 1;
                v = u + 1;
            } else {
                u = (rand() << 15 | rand()) % N + 1;
                v = (rand() << 15 | rand()) % N + 1;
            }
        } while (es[u].count(v) || u == v || v > N);
        e[i] = make_pair(u, v);
        es[u].insert(v);
        es[v].insert(u);
        if (i >= N && clock() < 2000) {
            for (int t = u; t != v; t = fath[t]) vis[t] = 1;
        }
    }
    for (int i = 2; i <= M; i ++) {
        if (rand() % 2) swap(e[i].first, e[i].second);
        int j = (rand() << 15 | rand()) % i + 1;
        swap(e[i], e[j]);
    }
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    return 0;
}