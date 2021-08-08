#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int N, P;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    N = 500000;
    P = 1e9;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int p = (rand() << 15 | rand()) % (P + 1);
        int k = 10;
        for (; k && rand() % 4 == 0; k --);
        p >>= k;
        printf("%d%c", p, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = (i - 1) / 10 + 1;
        j -= 1 + rand() % 10;
        j = max(j, 1) * 10;
        j = max(1, min(j, i - 1));
        printf("%d %d\n", j, i);
    }
    return 0;
}