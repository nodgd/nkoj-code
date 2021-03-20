#include <bits/stdc++.h>

using namespace std;

int p[200000 + 5];

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 6;
    int Q = 3;
    int Z = 4;
    printf("0\n%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        p[i] = p[j], p[j] = i;
    }
    for (int i = 2; i <= N; i ++) {
        int j = i - 1 - rand() % 10;
        j = max(j, 1);
        int z = (rand() << 15 | rand()) % Z + 1;
        printf("%d %d %d\n", p[i], p[j], z);
    }
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        p[i] = p[j], p[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", p[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        int y = (rand() << 15 | rand()) % N + 1;
        int z = (rand() << 15 | rand()) % N + 1;
        printf("%d %d %d\n", x, y, z);
    }
    return 0;
}