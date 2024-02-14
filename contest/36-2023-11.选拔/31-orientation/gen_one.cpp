#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
char fn[1000];

const int MAX_N = 100000 + 5;
const int MAX_M = 300000 + 5;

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
        Rand.seed(x);
    }

    int N = 1000;
    int M = 300000;
    int K = 0;
    static int p[MAX_N];
    static set<int> q;
    static vector<pair<int,int>> edge;
    static set<pair<int,int>> es;

    auto add_edge = [] (int x, int y) {
        if (!es.count(make_pair(x, y))) {
            es.insert(make_pair(x, y));
            es.insert(make_pair(y, x));
            edge.push_back(make_pair(x, y));
        }
    };

    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 2, p + N, Rand);
    shuffle(p + 2, p + N, Rand);
    q.insert(1), q.insert(N);
    for (int i = 1; (int)q.size() < K + 2; i ++) {
        int j = Rand() % N + 1;
        q.insert(j);
    }
    for (int l: q) {
        if (l == N) break;
        int r = *q.upper_bound(l);
        add_edge(p[l], p[r]);
        for (int i = l; i < r; i ++) {
            add_edge(p[i], p[i + 1]);
        }
    }
    int rd = 1e7;
    while ((int)edge.size() < M) {
        if (-- rd <= 0) break;
        int x = Rand() % N + 1, xl, xr, y;
        auto it = q.lower_bound(x);
        if (x == *it && x != N) it ++;
        xr = *it;
        it = -- q.upper_bound(x);
        if (x == *it && x != 1) it --;
        xl = *it;
        do {
            y = Rand() % (xr - xl + 1) + xl;
        } while (x == y);
        add_edge(x, y);
    }
    M = edge.size();
    printf("%d %d\n", N, M);
    for (int i = 0; i < M; i ++) {
        printf("%d %d\n", edge[i].first, edge[i].second);
    }
    return 0;
}