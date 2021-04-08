#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 1000;
    int M = 2000;
    int K = 233;
    int W = 10000;
    printf("%d %d %d\n", N, M, K);
    set<pair<int,int>> es;
    for (int i = 1, x, y; i <= M; i ++) {
        if (i < N) {
            y = i + 1;
            x = (rand() << 15 | rand()) % (y - 1) + 1;
        } else {
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % N + 1;
            } while (x == y || es.count(make_pair(x, y)));
        }
        int w = (rand() << 15 | rand()) % W + 1;
        printf("%d %d %d\n", x, y, w);
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
    }
    return 0;
}