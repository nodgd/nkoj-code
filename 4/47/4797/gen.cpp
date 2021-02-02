#include <bits/stdc++.h>

using namespace std;

int N, P, a[25][25];

int main() {
    srand(time(0));
    freopen("data/data5.in", "w", stdout);
    N = 20;
    P = 1e9 + 7;
    printf("%d\n", N);

    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (i < j) {
                a[i][j] = (rand() << 15 | rand()) % P;
                a[i][j] = rand() % 9 + 1;
                a[j][i] = a[i][j];
            }
            printf("%d%c", a[i][j], j < N ? ' ' : '\n');
        }
    }
    return 0;
}