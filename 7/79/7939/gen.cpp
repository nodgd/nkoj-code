#include <bits/stdc++.h>

using namespace std;

int f[22][500005], *a = f[0];

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    int N = 200000;
    int Q = 200000;
    int A = 1000000;
    int max_a = 0;
    printf("%d %d\n", N, Q);
    int a0 = rand() % (A / (N / 10)) + 1;
    for (int i = 1; i <= N; i ++ ) {
        a[i] = rand() % (A / (N / 10)) + 1;
        // a[i] = a0;
        printf("%d%c", a[i], i < N ? ' ' : '\n');
        max_a = max(max_a, a[i]);
    }
    for (int j = 1; 1 << j <= N; j ++) {
        for (int i = 1; i + (1 << j) - 1 <= N; i ++) {
            f[j][i] = max(f[j - 1][i], f[j - 1][i + (1 << j - 1)]);
        }
    }
    int x0 = (rand() << 15 | rand()) % (A - max_a + 1) + max_a;
    for (int i = 1; i <= Q; i ++) {
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        int j = 31 - __builtin_clz(r - l + 1);
        assert(l + (1 << j + 1) - 1 > r);
        assert(l + (1 << j) - 1 <= r);
        int xx = max(f[j][l], f[j][r - (1 << j) + 1]);
        int x = (rand() << 15 | rand()) % (A - xx + 1) + xx;
        // x = x0;
        printf("%d %d %d\n", l, r, x);
    }
    return 0;
}