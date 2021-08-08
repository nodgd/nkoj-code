#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 150 + 5;
const int MAX_M = 500 + 5;

int a[MAX_N];
char vis[MAX_N][MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datay.in", "w", stdout);

    int N = 150;
    int M = 500;
    int K = 2;
    printf("%d %d %d\n", N, M, K);
    for (int i = 1; i <= N; i ++) {
        a[i] = (rand() << 15 | rand()) % 10000 + 5;
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    random_shuffle(a + 1, a + 1 + N);
    random_shuffle(a + 1, a + 1 + N);
    random_shuffle(a + 1, a + 1 + N);
    random_shuffle(a + 1, a + 1 + N);
    random_shuffle(a + 1, a + 1 + N);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = rand() % N + 1;
            y = rand() % N + 1;
        } while (x >= y || vis[x][y]);
        vis[x][y] = 1;
        int z = rand() % 1000 + 1;
        printf("%d %d %d\n", x, y, z);
    }
    return 0;

}