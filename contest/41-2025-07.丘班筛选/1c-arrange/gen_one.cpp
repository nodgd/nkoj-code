#include <bits/stdc++.h>

using namespace std;

mt19937 Rand((random_device())());
const int MAX_N = 100000 + 5;

int b[MAX_N], c[MAX_N];

int main() {
    int T = 0, t = 1, N = 3;
    for (int n = 1; n <= N; n ++) {
        t *= n, T += t * t;
    }
    printf("%d\n", T);
    for (int n = 1; n <= N; n ++) {
        for (int i = 1; i <= n; i ++) b[i] = c[i] = i;
        do {
            do {
                printf("%d\n", n);
                for (int i = 1; i <= n; i ++) printf("%d%c", b[i], i < n ? ' ' : '\n');
                for (int i = 1; i <= n; i ++) printf("%d%c", c[i], i < n ? ' ' : '\n');
            } while (next_permutation(c + 1, c + 1 + n));
        } while (next_permutation(b + 1, b + 1 + n));
    }
    return 0;
}