#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 4;
    int Q = 5;
    int P1 = 5;
    int P2 = 5;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            int x = (rand() << 15 | rand()) % P1;
            printf("%d%c", x, j < N ? ' ' : '\n');
        }
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int x = (rand() << 15 | rand()) % P2;
        printf("%d%c", x, i < Q ? ' ' : '\n');
    }
    return 0;
}