#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 5;
    int M = 5;
    int V = 5;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = rand() % (V + V + 1) - V;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 6;
        if (op == 1 && N == 1) op --;
        if (op == 0) {
            int p = (rand() << 15 | rand()) % (N + 1);
            int n = rand() % 5 + 1;
            printf("INSERT %d %d ", p, n);
            for (int j = 1; j <= n; j ++) {
                int x = rand() % (V + V + 1) - V;
                printf("%d%c", x, j < n ? ' ' : '\n');
            }
            N += n;
        } else if (op == 1) {
            int p = (rand() << 15 | rand()) % N + 1;
            int n = (rand() << 15 | rand()) % min(N - 1, N - p + 1) + 1;
            printf("DELETE %d %d\n", p, n);
            N -= n;
        } else if (op == 2) {
            int p = (rand() << 15 | rand()) % N + 1;
            int n = (rand() << 15 | rand()) % (N - p + 1) + 1;
            int x = rand() % (V + V + 1) - V;
            printf("MAKE-SAME %d %d %d\n", p, n, x);
        } else if (op == 3) {
            int p = (rand() << 15 | rand()) % N + 1;
            int n = (rand() << 15 | rand()) % (N - p + 1) + 1;
            printf("REVERSE %d %d\n", p, n);
        } else if (op == 4) {
            int p = (rand() << 15 | rand()) % N + 1;
            int n = (rand() << 15 | rand()) % (N - p + 1) + 1;
            printf("GET-SUM %d %d\n", p, n);
        } else {
            printf("MAX-SUM\n");
        }
    }
    return 0;
}