#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, M, C;
int fath[MAX_N], a[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);

    N = 6;
    M = 3;
    C = 5;
    printf("%d %d\n\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j], a[j] = i;
    }
    // for (int i = 1; i <= N; i ++) {
    //     printf("%d,", a[i]);
    // }
    // printf("\n");
    for (int i = 2; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % (i - 1) + 1;
        fath[a[i]] = a[j];
    }
    fath[a[1]] = a[(rand() << 15 | rand()) % (N - 1) + 2];
    for (int i = 1; i <= N; i ++) {
        int c = (rand() << 15 | rand()) % C + 1;
        printf("%d %d\n", fath[i], c);
    }
    printf("\n");
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = (rand() << 15 | rand()) % N + 1;
            y = (rand() << 15 | rand()) % N + 1;
        } while (x == y);
        printf("%d %d\n", x, y);
    }
    return 0;
}