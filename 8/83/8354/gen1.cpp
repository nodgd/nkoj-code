#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int N, K, C;
int h[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);

    N = 300;
    K = 300;
    C = 1e6;
    printf("%d %d\n", N, K);
    for (int i = 1; i <= N; i ++) h[i] = i;
    random_shuffle(h + 1, h + 1 + N);
    random_shuffle(h + 1, h + 1 + N);
    random_shuffle(h + 1, h + 1 + N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", h[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= K; i ++) {
        int c = (rand() << 15 | rand()) % C + 1;
        int a = rand() % N + 1;
        int b = rand() % N + 1;
        int p = rand() % N + 1;
        if (a > b) swap(a, b);
        if (rand() % 5) p = a + rand() % (b - a + 1);
        printf("%d %d %d %d\n", p, c, a, b);
    }
    return 0;
}