#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 50;
    int M = 50;
    int R = 50000;
    int B = 100;
    int S = 10000;
    printf("%d %d %d\n", N, M, R);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int x = rand() % (B + 1);
            printf("%d%c", x, j < M ? ' ' : '\n');
        }
    }
    printf("\n");
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int x = rand() % (B + 1);
            printf("%d%c", x, j < M ? ' ' : '\n');
        }
    }
    printf("\n");
    for (int i = 1; i <= R; i ++) {
        int r1 = rand() % N + 1;
        int r2 = rand() % N + 1;
        int c1 = rand() % M + 1;
        int c2 = rand() % M + 1;
        int t = rand() % 2;
        int s = rand() % (S + 1);
        swap(r1, r1 < r2 ? r1 : r2);
        swap(c1, c1 < c2 ? c1 : c2);
        printf("%d %d %d %d %d %d\n", r1, c1, r2, c2, t, s);
    }
    return 0;
}