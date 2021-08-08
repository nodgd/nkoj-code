#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q, Z;
int a[MAX_N], c[MAX_N];
int K, p[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    N = 100000;
    Q = 100000;
    Z = 100000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j], a[j] = i;
    }
    int c1 = 1, c2 = N;
    for (int i = 1; i <= N; i ++) {
        int ty = rand() % 20;
        if (ty <= 9) c[i] = c1;
        else if (ty <= 18) c[i] = c2;
        else c[i] = (rand() << 15 | rand()) % N + 1;
        if (c[i] != c1 && c[i] != c2) {
            p[++ K] = c[i];
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", c[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j], a[j] = i;
    }
    for (int i = 2; i <= N; i ++) {
        int j = i - 1 - rand() % 5;
        j = max(j, 1), j = min(j, i - 1);
        int z = (rand() << 15 | rand()) % Z + 1;
        printf("%d %d %d\n", a[j], a[i], z);
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int x = rand() % 2 ? c1 : c2;
        int y = i;
        printf("%d %d\n", x, y);
    }
    return 0;
}