#include <bits/stdc++.h>

using namespace std;

int x[100000 + 5];

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    int N = 100000;
    int V = 20000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        x[i] = rand() % (V + 1);
        if (i > N * 0.25) x[i] = rand() % (V / 100 + 1) + (i & 1) * (V / 100 * 99);
        if (i > N * 0.50) x[i] = rand() % (V / 100 + 1) + (i % 3 == 0) * (V / 100 * 99);
        if (i > N * 0.75) x[i] = rand() % (V + 1);
    }
    // sort(x + 1, x + 1 + N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", x[i], i < N ? ' ' : '\n');
    }
    return 0;
}