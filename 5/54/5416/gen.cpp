#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, Q;
pair<int,int> e[MAX_N];
set<int> es[MAX_N];

int main() {
    srand(time(0));
    for (int T = 1; T <= 10; T ++) {
        N = T <= 2 ? 1000 : 
            100000;
        M = N;
        if (T == 4 || T == 6 || T == 7) {
            M = N - 1; 
        } else {
            N -= rand() % (N / 10);
        }
        Q = T <= 2 ? 1000 : 
            T == 3 ? 10 : 
            100000;
        for (int i = 1; i <= M; i ++) {
            int x, y;
            if (i < N) {
                x = i + 1;
                y = x >> 1;
                if (x > N * 0.25) y = x - 1;
                if (x > N * 0.50) y = x - 1 - rand() % 10;
                if (x > N * 0.75) y = (rand() << 15 | rand()) % (x - 1) + 1;
                if (T == 4) y = x - 1;
            } else {
                do {
                    x = (rand() << 15 | rand()) % N + 1;
                    y = (rand() << 15 | rand()) % N + 1;
                } while (x == y || es[x].count(y));
            }
            if (T == 4 || rand() % 2) {
                e[i] = make_pair(y, x);
            } else {
                e[i] = make_pair(x, y);
            }
            es[x].insert(y);
            es[y].insert(x);
        }
        for (int i = 1; i < M; i ++) {
            if (e[i].first == 1 && e[i].second == 2) {
                swap(e[i], e[M]);
            } else {
                int j = (rand() << 15 | rand()) % N + 1;
                swap(e[i], e[j]);
            }
        }

        string fn = "data/data" + to_string(T) + ".in";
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
                if (T == 5) z = N;
            } while (x == y || z < 3);
            fprintf(f, "%d %d %d\n", x, y, z);
        }
        fclose(f);

        for (int i = 1; i <= N; i ++) {
            es[i].clear();
        }
    }
    return 0;
}