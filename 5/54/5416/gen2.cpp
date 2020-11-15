#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, Q;
pair<int,int> e[MAX_N];
set<int> es[MAX_N];

int main() {
    srand(time(0));
    N = 6;
    M = N;
    Q = 4;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            x = i + 1;
            y = (rand() << 15 | rand()) % (x - 1) + 1;
        } else {
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % N + 1;
            } while (x == y || es[x].count(y));
        }
        if (rand() % 2) {
            e[i] = make_pair(y, x);
        } else {
            e[i] = make_pair(x, y);
        }
        es[x].insert(y);
        es[y].insert(x);
    }

    string fn = "datax2.in";
    FILE *f = fopen(fn.c_str(), "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    fprintf(f, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int x, y, z;
        do {
            x = (rand() << 15 | rand()) % N + 1;
            y = (rand() << 15 | rand()) % N + 1;
            z = (rand() << 15 | rand()) % N + 1;
        } while (x == y || z < 3);
        fprintf(f, "%d %d %d\n", x, y, z);
    }
    fclose(f);

    return 0;
}