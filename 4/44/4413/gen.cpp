#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data1.in", "w", stdout);
    int T = 300;
    printf("%d\n", T);
    int k[305] = {};
    for (int i = 1; i < 3e6; i ++) {
        int j = (rand() << 15 | rand()) % T + 1;
        if (rand() % 8) {
            j = rand() % 10 + 1;
        }
        k[j] ++;
    }
    k[T] = 1;
    int V = 1e9;
    for (int i = 1; i <= T; i ++) {
        int K = k[i];
        int N, M;
        do {
            N = (rand() << 15 | rand()) % V + 1;
            M = (rand() << 15 | rand()) % V + 1;
        } while (N < K || M < K);
        if (rand() % 6 == 0) {
            N = K + rand() % 5;
        } else if (rand() % 5 == 0) {
            M = K + rand() % 5;
        } else if (rand() % 4 == 0) {
            N = K + rand() % 5;
            M = K + rand() % 5;
        }
        printf("%d %d %d\n", N, M, K);
    }
    return 0;
}