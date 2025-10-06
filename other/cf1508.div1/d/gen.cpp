#include <bits/stdc++.h>

using namespace std;

int a[5005];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 500;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    for (int i = 1; i <= 50; i ++) {
        int x = rand() % N + 1;
        int y = rand() % N + 1;
        swap(a[x], a[y]);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d %d %d\n", i, (i - 1) * i >> 1, a[i]);
    }
    return 0;
}