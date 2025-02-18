#include <bits/stdc++.h>

using namespace std;

mt19937 Rand((random_device())());

int main() {
    int N = 2000;
    int K = 50;
    int Ty = 0;
    printf("%d %d %d\n", N, K, Ty);
    for (int x = 1; x <= N; x ++) {
        int k = min(K, x - 1);
        int p1 = Rand() % 100 + 1;
        int p2 = Rand() % 100 + 1;
        unsigned long long e1 = 0, e2 = 0;
        for (int i = 0; i < k; i ++) {
            if (Rand() % 1000 < p1) e1 |= 1ull << i;
            if (Rand() % 1000 < p2) e2 |= 1ull << i;
        }
        printf("%llu %llu\n", e1, e2);
    }
    return 0;
}