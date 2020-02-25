#include <bits/stdc++.h>

using namespace std;

set<int> e[5005];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data0.in", "w", stdout);
    int N = 500;
    int M = 5000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = 1 + rand() % 2;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        while (true) {
            int a = rand() % N + 1;
            int b = rand() % N + 1;
            int c = 100 - rand() % 2;
            if (e[a].count(b) == 0) {
                printf("%d %d %d\n", a, b, c);
                e[a].insert(b);
                e[b].insert(a);
                break;
            }
        }
    }
    return 0;
}