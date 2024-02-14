#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(3);

int main() {
    freopen("lunatic2.in", "w", stdout);
    int N = 50000;
    int M = 50000;
    int Q = 500000;
    int A = 1e9;
    printf("%d %d %d\n", N, M, Q);
    for (int i = 1; i <= M + Q; i ++) {
        int l1, r1, l2, r2, x;
        l1 = Rand() % N + 1;
        r1 = Rand() % N + 1;
        if (l1 > r1) swap(l1, r1);
        l2 = Rand() % N + 1;
        r2 = Rand() % N + 1;
        if (l2 > r2) swap(l2, r2);
        x = Rand() % A + 1;
        if (i <= M) {
            printf("%d %d %d %d %d\n", l1, l2, r1, r2, x);
        } else {
            printf("%d %d %d %d\n", l1, l2, r1, r2);
        }
    }
    return 0;
}