#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int a[MAX_N], b[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data20.in", "w", stdout);

    int N = 200000;
    int C = 1000000000;
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        j = max(1, i - 1 - rand() % 10);
        j = i;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        // b[i] = (rand() << 15 | rand()) % C + 1;
        b[i] = C - (rand() << 15 | rand()) % (C / 10);
    }
    if (1) {
        for (int i = 1; i <= 10000; i ++) {
            int x = (rand() << 15 | rand()) % N + 1;
            int y = (rand() << 15 | rand()) % N + 1;
            swap(a[x], a[y]);
            b[x] = rand() % 100 + 1;
            b[y] = rand() % 100 + 1;
        }
        int nn = 0;
        while (nn < N) {
            int n = (rand() << 15 | rand()) % 10000 + 1;
            n = min(n, N - nn);
            reverse(a + 1 + nn, a + 1 + nn + n);
            reverse(b + 1 + nn, b + 1 + nn + n);
            nn += n;
        }
    }

    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", b[i], i < N ? ' ' : '\n');
    }
    return 0;
}