#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 100 + 5;

int N, M, id[MAX_N];

int main() {
    srand(time(0));
    N = 1000;
    M = N + 100;
    
    string fn = "datax.in";
    FILE *f = fopen(fn.c_str(), "wb");
    fprintf(f, "%d %d\n", N, M);

    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        j = i;
        id[i] = id[j], id[j] = i;
    }
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            y = i + 1;
            x = max(1, y - 1 - rand() % 8);
            x = (rand() << 15 | rand()) % (y - 1) + 1;
        } else {
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = x + 1 + rand() % 1000;
            } while (x == y || y > N || es.count(make_pair(x, y)));
        }
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
        fprintf(f, "%d %d\n", id[x], id[y]);
    }
    es.clear();
    fclose(f);
    return 0;
}