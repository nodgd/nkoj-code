#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 100;
    int M = 4000;
    int Q = 1000;
    int X = 10000;
    printf("%d %d\n", N, M);
    set<pair<int,int>> e;
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        z = rand() % X + 1;
        if (i < N) {
            x = rand() % i + 1;
            y = i + 1;
            z = (z + 9) / 10;
        } else {
            do {
                x = rand() % N + 1;
                y = rand() % N + 1;
            } while (x == y || e.count(make_pair(x, y)));
        }
        printf("%d %d %d\n", x, y, z);
        e.insert(make_pair(x, y));
        e.insert(make_pair(y, x));
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int k, a, b;
        k = rand() % X + 1;
        a = rand() % N + 1;
        b = rand() % (N - 1) + 1;
        b += b >= a;
        printf("%d %d %d\n", k, a, b);
    }
    return 0;
}