#include <bits/stdc++.h>

using namespace std;

int a[1 << 20];

int main() {
    srand(time(0));
    freopen("data/data15.in", "w", stdout);
    int N = 1000000;
    int A = 2000000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        do {
            a[i] = (rand() << 15 | rand()) % (A + 1);
        } while (__builtin_popcount(a[i]) >= rand() % 4 + 3 && 0);
    }
    // sort(a + 1, a + 1 + N, [&] (int x, int y) {
    //     return x > y && rand() % 5;
    // });
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}