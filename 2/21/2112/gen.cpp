#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int k[MAX_N], x[MAX_N], y[MAX_N];

int main() {
    int N = 10;
    int K = 0;
    for (int i = 1; i <= N - 2; i += 2) {
        k[++ K] = 5;
        x[K] = i;
        y[K] = i + 2;
    }
    for (int i = 1; i <= N - 1; i ++) {
        k[++ K] = 2;
        x[K] = i;
        y[K] = i + 1;
    }
    k[++ K] = 1;
    x[K] = N;
    y[K] = 1;
    printf("%d %d\n", N, K);
    for (int i = 1; i <= K; i ++) {
        printf("%d %d %d\n", k[i], x[i], y[i]);
    }
    return 0;
}