#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(1234);
const int MAX_N = 100000 + 5;

int N, A, M;
int a[MAX_N], b[MAX_N];

int main() {
    N = 100000;
    A = 1 << 16;
    for (int i = 0; i < A; i ++) {
        int t = __builtin_popcount(i);
        if (t >= 2 && t <= 8) {
            b[M ++] = i;
        }
    }
    fprintf(stderr, "M=%d\n", M);
    for (int i = 1; i <= N; i ++) {
        a[i] = b[Rand() % M];
        if (Rand() % 100 == 0) {
            a[i] = Rand() % A;
        }
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", a[i]);
    }
    return 0;
}