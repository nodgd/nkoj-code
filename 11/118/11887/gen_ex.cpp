#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11887);
int sid, pid;
char fn[10000];

struct Edge {
    int a, x, b, y;
};

void gen_one(int N) {
    sprintf(fn, "data/hack%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    vector<Edge> edge;
    static int v[70];
    memset(v, 0, sizeof(v));
    for (int i = N * 2 - 1; i > 0; i --) {
        if (v[i]) continue;
        int j, a, x, b, y;
        do {
            j = Rand() % i;
            a = i % N, x = i / N;
            b = j % N, y = j / N;
        } while (a == b || v[j]);
        if (a > b) swap(a, b), swap(x, y);
        edge.push_back((Edge){a, x, b, y});
        v[i] = v[j] = 1;
    }
    int M = edge.size();
    fprintf(fin, "%d %d\n", N, M);
    for (auto e: edge) {
        assert(e.a < e.b);
        fprintf(fin, "%d %d %d %d\n", e.a + 1, e.x, e.b + 1, e.y);
    }
    fclose(fin);
    // sprintf(fn, "ljr.exe < data/hack%d-%02d.in > data/hack%d-%02d.out", sid, pid, sid, pid);
    // system(fn);
}

int main() {
    sid = 5, pid = 0;
    for (int i = 0; i < 100; i ++) {
        gen_one(22);
    }
}