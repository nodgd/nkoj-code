#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for(int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 1000000;
    int M = N;
    int C = N;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % C + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N / 3) j = i - 1;
        if (i > N / 3 * 2) j = (rand() << 15 | rand()) % (i - 1) + 1;
        printf("%d%c", j, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int u = (rand() << 15 | rand()) % N + 1;
        int v = (rand() << 15 | rand()) % N + 1;
        int x = (rand() << 15 | rand()) % C + 1;
        if (rand() & 1) {
            printf("1 %d %d %d\n", u, v, x);
        } else {
            printf("2 %d %d\n", u, v);
        }
    }
    return 0;
}