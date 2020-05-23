#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int a[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 500000;
    int M = 500000;
    int K = 50;
    int Q = 500000;
    int n = 5000;
    for (int i = 1; i <= n; i ++) {
        a[i] = (rand() << 15 | rand()) % N + 1;
    }
    printf("%d %d %d %d\n", N, M, K, Q);
    set<pair<int, int>> E;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = (rand() << 15 | rand()) % N + 1;
            y = (rand() << 15 | rand()) % N + 1;
            if (rand() % 6) {
                x = a[(rand() << 15 | rand()) % n + 1];
            }
            if (rand() % 6) {
                y = a[(rand() << 15 | rand()) % n + 1];
            }
        } while (x == y || E.count(make_pair(x, y)));
        printf("%d %d\n", x, y);
        E.insert(make_pair(x, y));
        E.insert(make_pair(y, x));
    }
    for (int i = 1; i <= Q; i ++) {
        int j, k;
        do {
            j = (rand() << 15 | rand()) % M + 1;
            k = (rand() << 15 | rand()) % K + 1;
            if (rand() % 6) {
                j = (rand() << 15 | rand()) % (M / 100) + 1;
            }
            if (rand() % 6) {
                k = (rand() << 15 | rand()) % (K / 10) + 1;
            }
        } while (false);
        printf("%d %d\n", j, k);
    }
    return 0;
}