#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
const double K = sqrt(1.25) - 0.5;      //0.618..

int N, A, a[MAX_N];

int get_pair(int x) {
    int y = x * K;
    if (x == ceil(y * (1 + K)) && get_pair(y) == x) {
        return y;
    } else {
        return ceil(x * (1 + K));
    }
}

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    N = 300000;
    A = 1000000000;
    int x0 = (rand() << 15 | rand()) % (A / 2) + 1;
    int y0 = get_pair(x0);
    for (int i = 1; i <= N; i ++) {
        if (i <= N * 0.3) {
            a[i] = (rand() << 15 | rand()) % A + 1;
        } else if (i <= N * 0.7) {
            do {
                int j = (rand() << 15 | rand()) % (i - 1) + 1;
                a[i] = get_pair(a[j]);
            } while (a[i] < 1 || a[i] > A);
        } else {
            a[i] = rand() & 1 ? x0 : y0;
        }
    }
    // random_shuffle(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(a[i], a[j]);
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}