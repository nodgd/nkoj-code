#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int a[MAX_N], b[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data6.in", "w", stdout);
    int A = 100000;
    int B = 1000;
    int M = 10000;
    printf("%d %d %d\n", A, B, M);
    for (int i = 1; i <= A; i ++) {
        a[i] = (rand() << 15 | rand()) % (M) + 1;
        printf("%d%c", a[i], i < A ? ' ' : '\n');
    }
    for (int j = 1; j <= B; j ++) {
        b[j] = (rand() << 15 | rand()) % (M) + 1;
        printf("%d%c", b[j], j < B ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int x = (rand() << 15 | rand()) % A + 1;
        int y = (rand() << 15 | rand()) % B + 1;
        int c = (rand() << 15 | rand()) % min(M, a[x] + b[y]) + 1;
        // int c = a[x] + b[y] - (rand() % 100 == -1);
        printf("%d %d %d\n", x, y, c);
    }
    return 0;
}