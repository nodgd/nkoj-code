#include <bits/stdc++.h>

using namespace std;

int x[100000 + 5];

int main(int argc, char* argv[]) {
    assert(argc == 2);
    int T = atoi(argv[1]);
    srand(T);
    for (int i = 1; i < 1e9; i += rand());
    char fn[100];
    sprintf(fn, "data/data%d.in", T);
    freopen(fn, "w", stdout);
    if (T == -3) T = 3;
    if (T == -4) T = 6;

    int N = 100000;
    if (T == 3) N = 100;
    if (T == 4) N = 1000;
    if (T == 5) N = 2000;
    
    int K = N / 3 + (rand() << 15 | rand()) % (N / 3) + 1;
    if (T == 1) K = N;
    if (T == 8) K = 20;
    if (T == 9) K = N - 20;

    int R = 10000;
    if (T == 3) R = 100;
    if (T == 5) R = 2000;
    R -= (rand() << 15 | rand()) % (R / 2);
    if (T == 4 || T == 7) R = 20;
    
    int X = 1e9;
    set<int> sx;
    if (T == 2) {
        R = X / N / 3;
        for (int i = 1; i <= N; i ++) {
            x[i] = x[i - 1] + R + R + (rand() << 15 | rand()) % (R / 4);
        }
    } else if (T == 5) {
        for (int i = 1; i <= N; i ++) {
            do {
                x[i] = (rand() << 15 | rand()) % (X + 1);
            } while (sx.count(x[i]));
            sx.insert(x[i]);
        }
    } else if (T == 6) {
        for (int i = 1; i <= N; i ++) {
            x[i] = x[i - 1] + 1 + (rand() << 15 | rand()) % (R + R + 1);
        }
    } else {
        x[1] = rand() % 10;
        for (int i = 2; i <= N; i ++) {
            x[i] = x[i - 1] + 1 + (rand() << 15 | rand()) % (R * 3);
            if (N * 0.00 < i && i <= N * 0.25 && rand() % 20) x[i] = x[i - 1] + 1 + rand() % 3;
            if (N * 0.25 < i && i <= N * 0.50 && rand() % 20) x[i] = x[i - 1] + R / (rand() % R + 1);
            if (N * 0.50 < i && i <= N * 0.75 && rand() % 20) x[i] = x[i - 1] + R + R - rand() % (R / 10);
        }
    }
    sort(x + 1, x + 1 + N);
    assert(0 <= x[1] && x[N] <= X);
    for (int i = 1; i < N; i ++) {
        assert(x[i] < x[i + 1]);
    }

    printf("%d %d %d\n", N, K, R);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", x[i], i < N ? ' ' : '\n');
    }
    return 0;
}