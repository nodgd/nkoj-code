#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    for (int T = 1; T <= 20; T ++) {
        int N = min(T + 1, 15);
        int M = 1000 - rand() % 200;
        printf("%d %d\n", N, M);
        for (int i = 1; i <= M; i ++) {
            int u = rand() % 2;
            int x = rand() % (N + i - 1) + 1;
            int y = rand() % (N + i - 1) + 1;
            int v = x > N, w = y > N;
            x -= v * N, y -= w * N;
            printf("%s %s %d %s %d\n", 
                u ? "min" : "max",
                v ? "b" : "a",
                x,
                w ? "b" : "a", 
                y
            );
        }
    }
    return 0;
}