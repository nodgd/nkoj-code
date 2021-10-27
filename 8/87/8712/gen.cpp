#include <bits/stdc++.h>

using namespace std;

struct Pair {
    int x, y, z;
} a[100000 + 5];

int main() {
    srand(time(0));
    int N = 99996;
    int n = N / 6;
    int x = 1e5, y = x * 3 - 2;
    for (int i = 1; i <= N; i ++) {
        if (i <= n) a[i] = (Pair) {y, 1, 1};
        else if (i <= n * 2) a[i] = (Pair) {1, y, 1};
        else if (i <= n * 3) a[i] = (Pair) {1, 1, y};
        else a[i] = (Pair) {x, x, x};
    }
    random_shuffle(a + 1, a + 1 + N);

    freopen("data/nodgd5.in", "w", stdout);
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d %d %d\n", a[i].x, a[i].y, a[i].z);
    }
    return 0;
}