#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
mt19937 Rand;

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

    int N = 500000;
    static int d[MAX_N];
    static pair<int,int> e[MAX_N];
    set<pair<int,int>> es;
    for (int i = 1; i <= N; i ++) {
        int x, y;
        if (i < N) {
            x = i + 1;
            do {
                y = Rand() % (x - 1) + 1;
            } while (d[y] >= 10);
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y || es.count(make_pair(x, y)) || d[x] >= 10 || d[y] >= 10);
        }
        es.insert(make_pair(x, y));
        e[i] = make_pair(x, y);
        d[x] ++, d[y] ++;
    }
    
    printf("%d\n", N);
    // shuffle(e + 1, e + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        int x = e[i].first, y = e[i].second;
        // if (Rand() & 1) swap(x, y);
        printf("%d %d\n", e[i].first, e[i].second);
    }
    return 0;
}
