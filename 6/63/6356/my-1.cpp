#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 2000 + 5;
const int MAX_E = 2000 * 1999 / 2 + 2000 * 5;

int N, X, Y, E;
int ax[MAX_N], ay[MAX_N], fath[MAX_N];
struct Edge {
    i64 d;
    int u, v;
    inline bool operator < (const Edge &e) const {
        return d < e.d;
    }
} e[MAX_E];

int get_fath(int u) {
    return u == fath[u] ? u : fath[u] = get_fath(fath[u]);
}

int main() {
    scanf("%d%d%d", &X, &Y, &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &ax[i], &ay[i]);
    }
    for (int i = 1; i <= N; i ++) {
        e[++ E] = (Edge) {min(4ll * ax[i] * ax[i], 4ll * (Y - ay[i]) * (Y - ay[i])), i, N + 1};
        e[++ E] = (Edge) {min(4ll * ay[i] * ay[i], 4ll * (X - ax[i]) * (X - ax[i])), i, N + 2};
        for (int j = i + 1; j <= N; j ++) {
            e[++ E] = (Edge) {1ll * (ax[i] - ax[j]) * (ax[i] - ax[j]) + 1ll * (ay[i] - ay[j]) * (ay[i] - ay[j]), i, j};
        }
    }
    sort(e + 1, e + 1 + E);
    for (int i = 1; i <= N + 2; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= E; i ++) {
        int u = get_fath(e[i].u);
        int v = get_fath(e[i].v);
        if (u != v) {
            if (u > v) swap(u, v);
            if (u == N + 1) {
                printf("%.2lf\n", sqrt(e[i].d) * 0.5);
                break;
            }
            fath[u] = v;
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}