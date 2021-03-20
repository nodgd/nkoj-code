#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("invert2.in", "wb", stdout);
    int T = 5;
    printf("%d\n", T);
    for (; T --; ) {
        int N = 300 - rand() % 100;
        int M = 2000 - rand() % 100;
        printf("%d %d\n", N, M);
        set<pair<int,int>> e;
        for (int i = 1; i <= M; i ++) {
            int x, y;
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % N + 1;
            } while (x == y || e.count(make_pair(x, y)));
            printf("%d %d\n", x, y);
            e.insert(make_pair(x, y));
            e.insert(make_pair(y, x));
        }
        for (int i = 1; i <= N; i ++) {
            int x = rand() >> 5 & 1;
            printf("%d", x);
        }
        printf("\n");
    }
    return 0;
}