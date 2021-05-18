#include <bits/stdc++.h>

using namespace std;

int a[100000 + 5];

int main() {
    srand(12345);
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);

    int N = 20;
    int D = rand() % 9 + 1;
    int A = 20;
    long long AA = 1000000000000000000ll;
    while (1) {
        __int128_t t = 1;
        for (int i = 1; i <= N; i ++) {
            a[i] = rand() % A + 1;
            t *= a[i];
            if (t > AA) break;
        }
        if (t <= AA) break;
    }
    printf("%d %d\n", N, D);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}