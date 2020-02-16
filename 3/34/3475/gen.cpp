#include <bits/stdc++.h>

using namespace std;

int a0[1000 + 5];
int a[1000 + 5];
int b[1000000 + 5];

inline int gcd(int x, int y) {
    while (y) {
        int t = x % y;
        x = y;
        y = t;
    }
    return x;
}

bool is_prime(int x) {
    if (x < 2) {
        return false;
    }
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 1000;
    int M = N * N;
    int A = 1000000000;
    int n = 20;
    for (int i = 1; i <= n; i ++) {
        a0[i] = (rand() << 15 | rand()) % (A / 100) + 1;
    }
    for (int i = 1; i <= N; i ++) {
        int j = rand() % n + 1;
        while (true) {
            a[i] = (rand() << 15 | rand()) % A + 1;
            a[i] -= a[i] % a0[j];
            if (a[i]) {
                break;
            }
        }
        if (i > 1 && rand() % 5 == 0) {
            a[i] = a[i - 1];
        }
    }
    for (int i = 1, k = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            b[k ++] = gcd(a[i], a[j]);
        }
    }
    for (int i = 1; i <= M; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(b[i], b[j]);
    }
    printf("%d\n", N);
    for (int i = 1; i <= M; i ++) {
        printf("%d%c", b[i], i < M ? ' ' : '\n');
    }
    return 0;
}