#include <bits/stdc++.h>

using namespace std;

int a[200000 + 5];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/12.in", "w", stdout);
    int N = 2000;
    int V = 3000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        a[i] = (rand() << 15 | rand()) % (V + 1);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}